#include "letters.h"

#include "../language.h"
#include "../platform/platform.h"
#include "game_data.h"
#include "game_pack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FONT_PACK "pack/PRELOAD.pak"
#define PAGES "font.txb"
#define CODES "kanzi.bin"

// Every page has 16 rows of 16 letters. The code of a letter and its Unicode character are in a list in the same order.
#define OLD_PAGES 12
#define OLD_LETTERS (OLD_PAGES * 256)
#define MOST_PAGES 64
#define HEAD 4
#define LETTER 6

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

int Letters_AreMissing(const char *pack)
{
    return !strcmp(pack, FONT_PACK) && Language_Get() != LANGUAGE_CHINESE && GameData_HasLanguage(LANGUAGE_CHINESE);
}

static uint8_t *LoadChinese(const char *name, int *size)
{
    char path[64];
    PlatformFile *file;
    uint8_t *data;
    snprintf(path, sizeof(path), "%s/" FONT_PACK "/%s", GameData_GetFolder(LANGUAGE_CHINESE), name);
    file = Platform_Open(PLATFORM_FOLDER_DATA, path, 0);
    *size = file ? (int)Platform_GetSize(file) : 0;
    data = file ? malloc((size_t)*size + 1) : 0;
    if (data && Platform_ReadAt(file, 0, data, *size) != *size) {
        free(data);
        data = 0;
    }
    if (file)
        Platform_Close(file);
    return data;
}

static int CountLetters(const uint8_t *data, int size)
{
    const int count = size >= HEAD ? (int)Read32(data) : 0;
    return count > 0 && count <= (size - HEAD) / LETTER ? count : 0;
}

static uint8_t *AddCodes(const uint8_t *data, int size, const uint8_t *chinese, int chineseSize, int *newSize)
{
    const int old = CountLetters(data, size), all = CountLetters(chinese, chineseSize);
    uint8_t *out;
    if (!old || old > OLD_LETTERS || all <= OLD_LETTERS)
        return 0;
    *newSize = HEAD + all * LETTER;
    out = calloc(1, (size_t)*newSize);
    if (!out)
        return 0;
    // A version can have fewer letters on its last page. No text has the code 0, so the room behind them stays empty.
    memcpy(out, chinese, HEAD);
    memcpy(out + HEAD, data + HEAD, (size_t)old * LETTER);
    memcpy(out + HEAD + OLD_LETTERS * LETTER, chinese + HEAD + OLD_LETTERS * LETTER, (size_t)(all - OLD_LETTERS) * LETTER);
    return out;
}

static uint8_t *AddPages(const uint8_t *data, int size, const uint8_t *chinese, int chineseSize, int *newSize)
{
    GamePack old, all;
    GamePackFile files[MOST_PAGES];
    int i;
    if (!GamePack_Open(&old, data, size) || !GamePack_Open(&all, chinese, chineseSize) || old.count != OLD_PAGES || all.count <= OLD_PAGES ||
        all.count > MOST_PAGES)
        return 0;
    for (i = 0; i < all.count; i++)
        GamePack_Next(&all, &files[i]);
    for (i = 0; i < OLD_PAGES; i++)
        GamePack_Next(&old, &files[i]);
    return GamePack_Make(files, all.count, newSize);
}

uint8_t *Letters_Add(const char *name, const uint8_t *data, int size, int *newSize)
{
    const int isFont = !strcmp(name, PAGES);
    uint8_t *chinese, *out;
    int chineseSize;
    if (!isFont && strcmp(name, CODES))
        return 0;
    chinese = LoadChinese(name, &chineseSize);
    if (!chinese)
        return 0;
    out = (isFont ? AddPages : AddCodes)(data, size, chinese, chineseSize, newSize);
    free(chinese);
    return out;
}
