#include "psp_save.h"

#include "notice.h"
#include "save_cipher.h"
#include "save_file.h"
#include "small_picture.h"

#include "../machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMPORT "psp/import"
#define EXPORT "psp/export"
#define PREFIX SAVE_GAME "DATA"
#define PREFIX_LENGTH 13
#define PLACES 100
#define SAVE_SIZE 0x67418
// Encryption puts one block in front.
#define ENCRYPTED_SIZE (SAVE_SIZE + CIPHER_BLOCK)
#define TITLE "Fate/EXTRA CCC"
#define PARENTAL_LEVEL 8

// PARAM.SFO: a header, a list of entries, their names and their values
#define SFO_MAGIC 0x46535000
#define SFO_VERSION 0x101
#define SFO_HEADER 20
#define SFO_ENTRY 16
#define SFO_ENTRIES 8
#define SFO_MOST 0x2000
#define SFO_BYTES 0x004
#define SFO_TEXT 0x204
#define SFO_NUMBER 0x404
#define FILE_LIST_SIZE 3168
#define PARAMS_SIZE 128
#define FILE_ENTRY 32
#define FILE_NAME_SIZE 13
#define DATA_FILE "SECURE.BIN"

#define ICON_WIDTH 144
#define ICON_HEIGHT 80
#define ICON_ROW (ICON_WIDTH * 3 + 1)
#define ICON_DATA (ICON_ROW * ICON_HEIGHT)

// From the game
extern unsigned char g_SaveKey[CIPHER_BLOCK];

typedef struct SfoWriter {
    uint8_t bytes[SFO_MOST];
    int count;
    int nameAt, valueAt;
    int names, values;
} SfoWriter;

typedef struct Counts {
    int done, bad, known, full;
} Counts;

typedef struct Buffers {
    // With room for the encrypted form, rounded up to a block
    uint8_t found[ENCRYPTED_SIZE + CIPHER_BLOCK];
    uint8_t other[SAVE_SIZE];
    uint16_t picture[SMALL_POINTS];
    Counts counts;
} Buffers;

static char s_Told[LANGUAGE_COUNT][160];
static const char *const s_ToldTexts[LANGUAGE_COUNT] = {s_Told[0], s_Told[1], s_Told[2]};

static const char s_Help[] =
    "Put folders of PSP saves (NPJH50505DATA00 and so on) here, then choose \"Import\" in the " MACHINE_TEXT("PC", "Mac") " Settings.\r\n"
    "The saves of PPSSPP are in PSP/SAVEDATA, those of a PSP in the same folder of its memory stick.\r\n"
    "\r\n"
    "PSPのセーブフォルダー（NPJH50505DATA00など）をここに入れてください。\r\n"
    "请把PSP存档文件夹（NPJH50505DATA00等）放到这里，然后在" MACHINE_TEXT("ＰＣ", "Ｍａｃ") "设置中选择“导入”。\r\n";

static void PutNumber(uint8_t *to, uint32_t value, int size)
{
    int i;
    for (i = 0; i < size; i++)
        to[i] = (uint8_t)(value >> (i * 8));
}

static uint32_t GetNumber(const uint8_t *from, int size)
{
    uint32_t value = 0;
    int i;
    for (i = 0; i < size; i++)
        value |= (uint32_t)from[i] << (i * 8);
    return value;
}

// The value of an entry, or 0. Nothing in the file is trusted.
static const uint8_t *FindEntry(const uint8_t *sfo, uint32_t size, const char *wanted, uint32_t *length)
{
    const uint32_t names = GetNumber(sfo + 8, 4), values = GetNumber(sfo + 12, 4), count = GetNumber(sfo + 16, 4);
    const uint32_t wantedSize = (uint32_t)strlen(wanted) + 1;
    uint32_t i;
    if (size < SFO_HEADER || GetNumber(sfo, 4) != SFO_MAGIC || names > size || values > size || count > size / SFO_ENTRY ||
        SFO_HEADER + count * SFO_ENTRY > size)
        return 0;
    for (i = 0; i < count; i++) {
        const uint8_t *entry = sfo + SFO_HEADER + i * SFO_ENTRY;
        const uint32_t name = names + GetNumber(entry, 2);
        const uint32_t at = GetNumber(entry + 12, 4);
        *length = GetNumber(entry + 4, 4);
        if (name + wantedSize <= size && !memcmp(sfo + name, wanted, wantedSize))
            return at <= size - values && *length <= size - values - at ? sfo + values + at : 0;
    }
    return 0;
}

static void ReadText(const uint8_t *sfo, uint32_t size, const char *name, char *out, uint32_t room)
{
    uint32_t length;
    const uint8_t *value = FindEntry(sfo, size, name, &length);
    if (value)
        memcpy(out, value, length < room ? length : room - 1);
}

static int ReadAll(const char *path, void *to, int least, int most)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_SAVE, path, 0);
    int64_t size;
    int isRead;
    if (!file)
        return 0;
    size = Platform_GetSize(file);
    isRead = size >= least && size <= most && Platform_ReadAt(file, 0, to, (int)size) == (int)size;
    Platform_Close(file);
    return isRead ? (int)size : 0;
}

static int64_t GetFileSize(const char *path)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_SAVE, path, 0);
    const int64_t size = file ? Platform_GetSize(file) : -1;
    if (file)
        Platform_Close(file);
    return size;
}

static int WriteAll(const char *path, const void *from, int size)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_SAVE, path, 1);
    int isWritten;
    if (!file)
        return 0;
    isWritten = Platform_Write(file, from, size) == size;
    return Platform_Close(file) && isWritten;
}

static void GetPlace(char *out, int size, int place)
{
    snprintf(out, size, "DATA%02d", place);
}

static int IsKnown(Buffers *buffers)
{
    char slot[16];
    int i;
    for (i = 0; i < PLACES; i++) {
        GetPlace(slot, sizeof(slot), i);
        if (SaveFile_Read(SAVE_GAME, slot, buffers->other, SAVE_SIZE) && !memcmp(buffers->found, buffers->other, SAVE_SIZE))
            return 1;
    }
    return 0;
}

// A damaged save still takes its place.
static int IsFree(int place)
{
    char slot[16], path[64];
    GetPlace(slot, sizeof(slot), place);
    snprintf(path, sizeof(path), SAVE_GAME "%s.sav", slot);
    return GetFileSize(path) < 0;
}

// The place it had, or the first one that is free
static int FindPlace(int wanted)
{
    int i;
    if (wanted >= 0 && IsFree(wanted))
        return wanted;
    for (i = 0; i < PLACES && !IsFree(i); i++) {
    }
    return i < PLACES ? i : -1;
}

static int ReadPlace(const char *name)
{
    const char *digits = name + PREFIX_LENGTH;
    return digits[0] >= '0' && digits[0] <= '9' && digits[1] >= '0' && digits[1] <= '9' && !digits[2]
        ? (digits[0] - '0') * 10 + digits[1] - '0'
        : -1;
}

// The list of files has a checksum behind each name.
static int Decrypt(const uint8_t *sfo, uint32_t size, uint8_t *data)
{
    uint32_t length, at;
    const uint8_t *list = FindEntry(sfo, size, "SAVEDATA_FILE_LIST", &length);
    for (at = 0; list && at + FILE_ENTRY <= length; at += FILE_ENTRY) {
        if (!memcmp(list + at, DATA_FILE, sizeof(DATA_FILE)))
            return SaveCipher_Open(data, ENCRYPTED_SIZE, g_SaveKey, list + at + FILE_NAME_SIZE);
    }
    return 0;
}

static int ReadData(const char *path, const uint8_t *sfo, uint32_t size, uint8_t *data)
{
    const int dataSize = ReadAll(path, data, SAVE_SIZE, ENCRYPTED_SIZE);
    return dataSize == SAVE_SIZE || (dataSize == ENCRYPTED_SIZE && Decrypt(sfo, size, data));
}

static void ImportFolder(void *argument, const char *name, int isFolder)
{
    Buffers *buffers = argument;
    Counts *counts = &buffers->counts;
    SaveInfo info;
    uint8_t sfo[SFO_MOST];
    char path[320], slot[16];
    int size, place;
    if (!isFolder || strncmp(name, PREFIX, PREFIX_LENGTH) || strlen(name) > 64)
        return;
    snprintf(path, sizeof(path), IMPORT "/%s/PARAM.SFO", name);
    size = ReadAll(path, sfo, SFO_HEADER, sizeof(sfo));
    snprintf(path, sizeof(path), IMPORT "/%s/SECURE.BIN", name);
    if (!size || !ReadData(path, sfo, size, buffers->found)) {
        counts->bad++;
        return;
    }
    if (IsKnown(buffers)) {
        counts->known++;
        return;
    }
    place = FindPlace(ReadPlace(name));
    if (place < 0) {
        counts->full++;
        return;
    }
    memset(&info, 0, sizeof(info));
    ReadText(sfo, size, "SAVEDATA_TITLE", info.title, sizeof(info.title));
    ReadText(sfo, size, "SAVEDATA_DETAIL", info.detail, sizeof(info.detail));
    Platform_GetLocalDate(&info.date);
    GetPlace(slot, sizeof(slot), place);
    if (SaveFile_Write(SAVE_GAME, slot, &info, buffers->found, SAVE_SIZE, 0))
        counts->done++;
    else
        counts->bad++;
}

static void AddTold(const char *japanese, const char *english, const char *chinese, int number)
{
    const char *const formats[LANGUAGE_COUNT] = {japanese, english, chinese};
    int i;
    for (i = 0; number && i < LANGUAGE_COUNT; i++) {
        const size_t used = strlen(s_Told[i]);
        const char *space = used ? "  " : "";
        char part[96];
        snprintf(part, sizeof(part), formats[i], number);
        snprintf(s_Told[i] + used, sizeof(s_Told[i]) - used, "%s%s", space, part);
    }
}

void PspSave_Import(void)
{
    static const char *const nothing[LANGUAGE_COUNT] = {
        "ＰＳＰのセーブを psp/import に入れてください", "Put PSP saves in the folder psp/import first", "请把ＰＳＰ存档放入 psp/import"};
    Buffers *buffers = calloc(1, sizeof(*buffers));
    Counts *counts;
    if (!buffers)
        return;
    // This also makes the folder.
    WriteAll(IMPORT "/READ ME.txt", s_Help, sizeof(s_Help) - 1);
    Platform_ListFolder(PLATFORM_FOLDER_SAVE, IMPORT, ImportFolder, buffers);
    counts = &buffers->counts;
    memset(s_Told, 0, sizeof(s_Told));
    AddTold("取り込み：%d", "Imported: %d", "已导入：%d", counts->done);
    AddTold("取り込み済み：%d", "Already here: %d", "已存在：%d", counts->known);
    AddTold("読めない：%d", "Not readable: %d", "无法读取：%d", counts->bad);
    AddTold("空きなし：%d", "No free place: %d", "没有空位：%d", counts->full);
    Notice_Show(s_Told[0][0] ? s_ToldTexts : nothing);
    free(buffers);
}

static void AddEntry(SfoWriter *sfo, const char *name, int kind, const void *value, int length, int room)
{
    uint8_t *entry = sfo->bytes + SFO_HEADER + sfo->count++ * SFO_ENTRY;
    PutNumber(entry, sfo->names, 2);
    PutNumber(entry + 2, kind, 2);
    PutNumber(entry + 4, length, 4);
    PutNumber(entry + 8, room, 4);
    PutNumber(entry + 12, sfo->values, 4);
    memcpy(sfo->bytes + sfo->nameAt + sfo->names, name, strlen(name) + 1);
    memcpy(sfo->bytes + sfo->valueAt + sfo->values, value, length);
    sfo->names += (int)strlen(name) + 1;
    sfo->values += room;
}

static void AddText(SfoWriter *sfo, const char *name, const char *text, int room)
{
    AddEntry(sfo, name, SFO_TEXT, text, (int)strlen(text) + 1, room);
}

// Entries have to be in the order of their names. An empty SAVEDATA_PARAMS says that nothing is encrypted.
static int WriteSfo(const char *path, const char *folder, const SaveInfo *info)
{
    static const char names[] = "CATEGORY\0PARENTAL_LEVEL\0SAVEDATA_DETAIL\0SAVEDATA_DIRECTORY\0SAVEDATA_FILE_LIST\0SAVEDATA_PARAMS\0"
                                "SAVEDATA_TITLE\0TITLE";
    static const uint8_t params[PARAMS_SIZE];
    static const uint8_t files[FILE_LIST_SIZE] = "SECURE.BIN";
    static SfoWriter sfo;
    uint8_t level[4];
    memset(&sfo, 0, sizeof(sfo));
    sfo.nameAt = SFO_HEADER + SFO_ENTRIES * SFO_ENTRY;
    sfo.valueAt = (sfo.nameAt + (int)sizeof(names) + 3) & ~3;
    PutNumber(level, PARENTAL_LEVEL, 4);
    AddText(&sfo, "CATEGORY", "MS", 4);
    AddEntry(&sfo, "PARENTAL_LEVEL", SFO_NUMBER, level, 4, 4);
    AddText(&sfo, "SAVEDATA_DETAIL", info->detail, SAVE_DETAIL_SIZE);
    AddText(&sfo, "SAVEDATA_DIRECTORY", folder, 64);
    AddEntry(&sfo, "SAVEDATA_FILE_LIST", SFO_BYTES, files, FILE_LIST_SIZE, FILE_LIST_SIZE);
    AddEntry(&sfo, "SAVEDATA_PARAMS", SFO_BYTES, params, PARAMS_SIZE, PARAMS_SIZE);
    AddText(&sfo, "SAVEDATA_TITLE", info->title, SAVE_TITLE_SIZE);
    AddText(&sfo, "TITLE", TITLE, 128);
    PutNumber(sfo.bytes, SFO_MAGIC, 4);
    PutNumber(sfo.bytes + 4, SFO_VERSION, 4);
    PutNumber(sfo.bytes + 8, sfo.nameAt, 4);
    PutNumber(sfo.bytes + 12, sfo.valueAt, 4);
    PutNumber(sfo.bytes + 16, sfo.count, 4);
    return WriteAll(path, sfo.bytes, sfo.valueAt + sfo.values);
}

static void PutBig(uint8_t *to, uint32_t value)
{
    int i;
    for (i = 0; i < 4; i++)
        to[i] = (uint8_t)(value >> (24 - i * 8));
}

static uint8_t *PutChunk(uint8_t *to, const char *kind, const uint8_t *data, int size)
{
    uint32_t check = 0xFFFFFFFF;
    int i, bit;
    PutBig(to, size);
    memcpy(to + 4, kind, 4);
    memmove(to + 8, data, size);
    for (i = 4; i < size + 8; i++) {
        check ^= to[i];
        for (bit = 0; bit < 8; bit++)
            check = check >> 1 ^ (check & 1 ? 0xEDB88320 : 0);
    }
    PutBig(to + 8 + size, ~check);
    return to + 12 + size;
}

// The picture of the list, as a PNG whose data is not compressed
static void WriteIcon(const char *path, const uint16_t *picture)
{
    static const uint8_t magic[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    static uint8_t data[ICON_DATA + 11];
    static uint8_t file[sizeof(data) + 100];
    uint8_t header[13] = {0};
    uint8_t *at = data + 7;
    uint32_t low = 1, high = 0;
    int x, y, i;
    for (y = 0; y < ICON_HEIGHT; y++) {
        *at++ = 0;
        for (x = 0; x < ICON_WIDTH; x++) {
            const uint16_t color = picture[y * SMALL_HEIGHT / ICON_HEIGHT * SMALL_WIDTH + x * SMALL_WIDTH / ICON_WIDTH];
            *at++ = (uint8_t)((color & 31) * 255 / 31);
            *at++ = (uint8_t)((color >> 5 & 63) * 255 / 63);
            *at++ = (uint8_t)((color >> 11) * 255 / 31);
        }
    }
    for (i = 0; i < ICON_DATA; i++) {
        low = (low + data[7 + i]) % 65521;
        high = (high + low) % 65521;
    }
    data[0] = 0x78;
    data[1] = 1;
    data[2] = 1;
    PutNumber(data + 3, ICON_DATA, 2);
    PutNumber(data + 5, ~(uint32_t)ICON_DATA, 2);
    PutBig(at, high << 16 | low);
    PutBig(header, ICON_WIDTH);
    PutBig(header + 4, ICON_HEIGHT);
    header[8] = 8;
    header[9] = 2;
    memcpy(file, magic, sizeof(magic));
    at = PutChunk(file + sizeof(magic), "IHDR", header, sizeof(header));
    at = PutChunk(at, "IDAT", data, sizeof(data));
    at = PutChunk(at, "IEND", data, 0);
    WriteAll(path, file, (int)(at - file));
}

static int ExportPlace(int place, Buffers *buffers)
{
    char slot[16], folder[32], path[96];
    SaveInfo info;
    int isDone;
    GetPlace(slot, sizeof(slot), place);
    if (!SaveFile_ReadInfo(SAVE_GAME, slot, &info) || !SaveFile_Read(SAVE_GAME, slot, buffers->found, SAVE_SIZE))
        return 0;
    snprintf(folder, sizeof(folder), SAVE_GAME "%s", slot);
    snprintf(path, sizeof(path), EXPORT "/%s/SECURE.BIN", folder);
    isDone = WriteAll(path, buffers->found, SAVE_SIZE);
    snprintf(path, sizeof(path), EXPORT "/%s/PARAM.SFO", folder);
    isDone = isDone && WriteSfo(path, folder, &info);
    snprintf(path, sizeof(path), EXPORT "/%s/ICON0.PNG", folder);
    if (isDone && SaveFile_ReadPicture(SAVE_GAME, slot, buffers->picture))
        WriteIcon(path, buffers->picture);
    return isDone;
}

void PspSave_Export(void)
{
    static const char *const nothing[LANGUAGE_COUNT] = {"セーブデータがありません", "There are no saves yet", "没有存档"};
    Buffers *buffers = calloc(1, sizeof(*buffers));
    int count = 0;
    int i;
    if (!buffers)
        return;
    for (i = 0; i < PLACES; i++)
        count += ExportPlace(i, buffers);
    memset(s_Told, 0, sizeof(s_Told));
    AddTold("psp/export に書き出し：%d", "Written to psp/export: %d", "已导出到 psp/export：%d", count);
    Notice_Show(count ? s_ToldTexts : nothing);
    free(buffers);
}
