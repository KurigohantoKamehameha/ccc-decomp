// See save_file.h. Header, texts, the data, and in newer saves a small picture. Numbers have their lowest byte first on every machine.
#include "save_file.h"

#include "small_picture.h"

#include <stdio.h>
#include <string.h>

// Fate/Extra in Japan and in America
#define FIRST_GAME "NPJH50247"
#define FIRST_GAME_ENGLISH "ULUS10576"
#define MAGIC "CCCSAVE1"
#define HEADER_NUMBERS 8
#define TEXT_START (8 + HEADER_NUMBERS * 4)
#define DATA_START (TEXT_START + SAVE_TITLE_SIZE + SAVE_DETAIL_SIZE)
#define PICTURE_SIZE (SMALL_POINTS * 2)
#define BACKUPS 3
#define CHECK_START 2166136261u
#define COPY_SIZE 4096

enum {
    NUMBER_SIZE,
    NUMBER_CHECK,
    NUMBER_DATE
};

static void GetName(char *out, int size, const char *game, const char *slot, const char *ending)
{
    snprintf(out, size, "%s%s.%s", game, slot, ending);
}

// Backup 0 is the save itself, 1 the one before it, and so on.
static void GetBackupName(char *out, int size, const char *game, const char *slot, int backup)
{
    char ending[16];
    char name[64];
    snprintf(ending, sizeof(ending), backup ? "%d.sav" : "sav", backup);
    GetName(name, sizeof(name), game, slot, ending);
    snprintf(out, size, "%s%s", backup ? "backup/" : "", name);
}

static void PutNumber(uint8_t *to, uint32_t value)
{
    int i;
    for (i = 0; i < 4; i++)
        to[i] = value >> (i * 8);
}

static uint32_t GetNumber(const uint8_t *from)
{
    return from[0] | from[1] << 8 | from[2] << 16 | (uint32_t)from[3] << 24;
}

static uint32_t AddToCheck(uint32_t check, const uint8_t *data, int size)
{
    while (size--)
        check = (check ^ *data++) * 16777619u;
    return check;
}

static uint32_t GetCheck(const uint8_t *texts, const void *data, int size)
{
    return AddToCheck(AddToCheck(CHECK_START, texts, SAVE_TITLE_SIZE + SAVE_DETAIL_SIZE), data, size);
}

static int IsGood(PlatformFile *file, const uint8_t *header)
{
    const uint32_t size = GetNumber(header + 8 + NUMBER_SIZE * 4);
    uint32_t check = AddToCheck(CHECK_START, header + TEXT_START, SAVE_TITLE_SIZE + SAVE_DETAIL_SIZE);
    uint8_t part[COPY_SIZE];
    uint32_t done;
    const int64_t rest = Platform_GetSize(file) - DATA_START - size;
    if (rest != 0 && rest != PICTURE_SIZE)
        return 0;
    for (done = 0; done < size; done += COPY_SIZE) {
        const int length = size - done < COPY_SIZE ? (int)(size - done) : COPY_SIZE;
        if (Platform_ReadAt(file, (int64_t)DATA_START + done, part, length) != length)
            return 0;
        check = AddToCheck(check, part, length);
    }
    return check == GetNumber(header + 8 + NUMBER_CHECK * 4);
}

static PlatformFile *OpenBackup(const char *game, const char *slot, int backup, uint8_t *header, int *isThere)
{
    char name[80];
    PlatformFile *file;
    GetBackupName(name, sizeof(name), game, slot, backup);
    file = Platform_Open(PLATFORM_FOLDER_SAVE, name, 0);
    *isThere = file != 0;
    if (!file)
        return 0;
    if (Platform_ReadAt(file, 0, header, DATA_START) == DATA_START && !memcmp(header, MAGIC, 8) && IsGood(file, header))
        return file;
    Platform_Close(file);
    return 0;
}

// Opens the save, or the newest good backup when it is damaged. One the player deleted does not come back.
static PlatformFile *OpenSave(const char *game, const char *slot, uint8_t *header)
{
    int isThere, isBackupThere, i;
    PlatformFile *file = OpenBackup(game, slot, 0, header, &isThere);
    for (i = 1; !file && isThere && i <= BACKUPS; i++) {
        file = OpenBackup(game, slot, i, header, &isBackupThere);
        if (file)
            Platform_Log("a damaged save was replaced by its backup");
    }
    return file;
}

// A copy, so that the save itself is there all the time.
static void Copy(PlatformFile *from, const char *name)
{
    PlatformFile *to = Platform_Open(PLATFORM_FOLDER_SAVE, name, 1);
    const int64_t size = Platform_GetSize(from);
    uint8_t part[COPY_SIZE];
    int64_t done;
    int isWritten = to != 0;
    for (done = 0; isWritten && done < size; done += COPY_SIZE) {
        const int length = size - done < COPY_SIZE ? (int)(size - done) : COPY_SIZE;
        isWritten = Platform_ReadAt(from, done, part, length) == length && Platform_Write(to, part, length) == length;
    }
    if (to)
        isWritten &= Platform_Close(to);
    if (to && !isWritten)
        Platform_Remove(PLATFORM_FOLDER_SAVE, name);
}

static void KeepBackup(const char *game, const char *slot)
{
    uint8_t header[DATA_START];
    char from[80];
    char to[80];
    int isThere, i;
    PlatformFile *file = OpenBackup(game, slot, 0, header, &isThere);
    // A damaged save must not push out a good backup.
    if (!file)
        return;
    for (i = BACKUPS; i > 1; i--) {
        GetBackupName(from, sizeof(from), game, slot, i - 1);
        GetBackupName(to, sizeof(to), game, slot, i);
        Platform_Rename(PLATFORM_FOLDER_SAVE, from, to);
    }
    GetBackupName(to, sizeof(to), game, slot, 1);
    Copy(file, to);
    Platform_Close(file);
}

int SaveFile_ReadInfo(const char *game, const char *slot, SaveInfo *info)
{
    uint8_t header[DATA_START];
    int date[6];
    int i;
    PlatformFile *file = OpenSave(game, slot, header);
    if (!file)
        return 0;
    Platform_Close(file);
    memcpy(info->title, header + TEXT_START, SAVE_TITLE_SIZE);
    memcpy(info->detail, header + TEXT_START + SAVE_TITLE_SIZE, SAVE_DETAIL_SIZE);
    info->title[SAVE_TITLE_SIZE - 1] = info->detail[SAVE_DETAIL_SIZE - 1] = 0;
    for (i = 0; i < 6; i++)
        date[i] = GetNumber(header + 8 + (NUMBER_DATE + i) * 4);
    info->date = (PlatformDate){date[0], date[1], date[2], date[3], date[4], date[5]};
    return 1;
}

int SaveFile_Read(const char *game, const char *slot, void *data, int size)
{
    uint8_t header[DATA_START];
    int isGood;
    PlatformFile *file = OpenSave(game, slot, header);
    if (!file)
        return 0;
    isGood = GetNumber(header + 8 + NUMBER_SIZE * 4) == (uint32_t)size && Platform_ReadAt(file, DATA_START, data, size) == size;
    Platform_Close(file);
    return isGood;
}

int SaveFile_ReadPicture(const char *game, const char *slot, uint16_t *picture)
{
    static uint8_t bytes[PICTURE_SIZE];
    uint8_t header[DATA_START];
    PlatformFile *file = OpenSave(game, slot, header);
    int isThere, i;
    if (!file)
        return 0;
    isThere = Platform_ReadAt(file, DATA_START + (int64_t)GetNumber(header + 8 + NUMBER_SIZE * 4), bytes, PICTURE_SIZE) == PICTURE_SIZE;
    Platform_Close(file);
    for (i = 0; isThere && i < SMALL_POINTS; i++)
        picture[i] = bytes[i * 2] | bytes[i * 2 + 1] << 8;
    return isThere;
}

static int WritePicture(PlatformFile *file, const uint16_t *picture)
{
    static uint8_t bytes[PICTURE_SIZE];
    int i;
    for (i = 0; i < SMALL_POINTS; i++) {
        bytes[i * 2] = picture[i] & 0xFF;
        bytes[i * 2 + 1] = picture[i] >> 8;
    }
    return Platform_Write(file, bytes, PICTURE_SIZE) == PICTURE_SIZE;
}

int SaveFile_Write(
    const char *game, const char *slot, const SaveInfo *info, const void *data, int size, const uint16_t *picture)
{
    const int date[6] = {
        info->date.year, info->date.month, info->date.day, info->date.hour, info->date.minute, info->date.second};
    uint8_t header[DATA_START] = MAGIC;
    char name[64];
    char temporary[64];
    PlatformFile *file;
    int isWritten, i;
    memcpy(header + TEXT_START, info->title, SAVE_TITLE_SIZE);
    memcpy(header + TEXT_START + SAVE_TITLE_SIZE, info->detail, SAVE_DETAIL_SIZE);
    PutNumber(header + 8 + NUMBER_SIZE * 4, size);
    PutNumber(header + 8 + NUMBER_CHECK * 4, GetCheck(header + TEXT_START, data, size));
    for (i = 0; i < 6; i++)
        PutNumber(header + 8 + (NUMBER_DATE + i) * 4, date[i]);
    GetName(name, sizeof(name), game, slot, "sav");
    GetName(temporary, sizeof(temporary), game, slot, "tmp");
    file = Platform_Open(PLATFORM_FOLDER_SAVE, temporary, 1);
    if (!file)
        return 0;
    isWritten = Platform_Write(file, header, sizeof(header)) == sizeof(header) && Platform_Write(file, data, size) == size;
    isWritten = isWritten && (!picture || WritePicture(file, picture));
    isWritten &= Platform_Close(file);
    if (isWritten)
        KeepBackup(game, slot);
    if (isWritten && Platform_Rename(PLATFORM_FOLDER_SAVE, temporary, name))
        return 1;
    Platform_Remove(PLATFORM_FOLDER_SAVE, temporary);
    return 0;
}

int SaveFile_IsPspFolder(const char *game, const char *slot)
{
    char name[64];
    PlatformFile *file;
    snprintf(name, sizeof(name), "%s%s/PARAM.SFO", game, slot);
    file = Platform_Open(PLATFORM_FOLDER_SAVE, name, 0);
    if (!file && !strcmp(game, FIRST_GAME)) {
        snprintf(name, sizeof(name), FIRST_GAME_ENGLISH "%s/PARAM.SFO", slot);
        file = Platform_Open(PLATFORM_FOLDER_SAVE, name, 0);
    }
    if (!file)
        return 0;
    Platform_Close(file);
    return 1;
}

int SaveFile_Remove(const char *game, const char *slot)
{
    char name[64];
    GetName(name, sizeof(name), game, slot, "sav");
    return Platform_Remove(PLATFORM_FOLDER_SAVE, name);
}
