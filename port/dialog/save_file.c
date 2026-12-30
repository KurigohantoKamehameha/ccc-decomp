// See save_file.h. Header, texts, then the data. Numbers have their lowest byte first on every machine.
#include "save_file.h"

#include <stdio.h>
#include <string.h>

#define MAGIC "CCCSAVE1"
#define HEADER_NUMBERS 8
#define TEXT_START (8 + HEADER_NUMBERS * 4)
#define DATA_START (TEXT_START + SAVE_TITLE_SIZE + SAVE_DETAIL_SIZE)

enum {
    NUMBER_SIZE,
    NUMBER_CHECK,
    NUMBER_DATE
};

static void GetName(char *out, int size, const char *game, const char *slot, const char *ending)
{
    snprintf(out, size, "%s%s.%s", game, slot, ending);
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
    return AddToCheck(AddToCheck(2166136261u, texts, SAVE_TITLE_SIZE + SAVE_DETAIL_SIZE), data, size);
}

static PlatformFile *OpenSave(const char *game, const char *slot, uint8_t *header)
{
    char name[64];
    PlatformFile *file;
    GetName(name, sizeof(name), game, slot, "sav");
    file = Platform_Open(PLATFORM_FOLDER_SAVE, name, 0);
    if (!file)
        return 0;
    if (Platform_ReadAt(file, 0, header, DATA_START) == DATA_START && !memcmp(header, MAGIC, 8))
        return file;
    Platform_Close(file);
    return 0;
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
    isGood = GetNumber(header + 8 + NUMBER_SIZE * 4) == (uint32_t)size &&
             Platform_ReadAt(file, DATA_START, data, size) == size &&
             GetNumber(header + 8 + NUMBER_CHECK * 4) == GetCheck(header + TEXT_START, data, size);
    Platform_Close(file);
    return isGood;
}

int SaveFile_Write(const char *game, const char *slot, const SaveInfo *info, const void *data, int size)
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
    isWritten &= Platform_Close(file);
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
