#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
#include "game/file_funcs.h"
#include "game/font_globals.h"
#include "game/glyph_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/save_data_params.h"
#include "game/save_dialog.h"
#include "game/story_vars.h"
#include "game/system_dialog_globals.h"
#include "game/var_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/chara_ids.h"

extern "C" {
extern char g_SaveIconPaths[UNSIZED];
extern char D_08A1D0A8[UNSIZED];
extern char D_08A1D0E8[UNSIZED];
extern char D_08A1D110[UNSIZED];
extern char D_08A1D12C[UNSIZED];
extern char D_08A1D130[UNSIZED];
extern char D_08A1D134[UNSIZED];
extern char D_08A1D140[UNSIZED];
extern char D_08A1D14C[UNSIZED];
extern char D_08A1D158[UNSIZED];
extern char D_08A1D168[UNSIZED];
extern int g_SaveTitleNamesReady;
extern const char D_08A1D190[UNSIZED];
extern const char D_08A1D198[UNSIZED];
extern const char D_08A1D1A8[UNSIZED];
extern const char D_08A1D1B0[UNSIZED];
extern const char D_08A1D1BC[UNSIZED];
extern const char D_08A1D1C4[UNSIZED];
extern const char D_08A1D1CC[UNSIZED];
extern const char D_08A1D1D4[UNSIZED];
extern const char D_08A1D1DC[UNSIZED];
extern const char D_08A1D1E4[UNSIZED];
extern const char D_08A1D1EC[UNSIZED];
extern const char D_08A1D1F4[UNSIZED];
extern const char D_08A1D1FC[UNSIZED];
extern const char D_08A1D200[UNSIZED];
}

void SaveData_SetIsClearData(unsigned char isClearData)
{
    g_IsClearData = isClearData;
}

unsigned char SaveData_IsClearData(void)
{
    return g_IsClearData;
}

void SaveData_SetNameShift(unsigned char nameShift)
{
    g_NameShift = nameShift;
}

unsigned char SaveData_GetNameShift(void)
{
    return g_NameShift;
}

void SaveData_SetSystemParams(Addr dialog, Param *param)
{
    SaveDataParams *p1 = (SaveDataParams *)param;
    p1->language = 0;
    p1->buttonSwap = 0;
    p1->graphicsThread = 0x12;
    p1->accessThread = 0x14;
    p1->fontThread = 0x13;
    p1->soundThread = 0x11;
}

void *SaveData_LoadIconFile(SaveDialog *saveDialog, int index, int *outSize)
{
    return File_Load(g_SaveIconPaths + index * 0xff, 0, outSize, 0xffffffff, 0, 0);
}

void SaveData_FormatSfo(int *dataPtr, Addr outParams)
{
    int saveData;
    unsigned char unused[4];

    saveData = *dataPtr;
    SaveData_FormatTitle((UAddr)unused, (char *)(outParams + 0x100), (void *)AS_POINTER(saveData + 8));
    SaveData_FormatDetail(unused, (char *)(outParams + 0x180), (Save *)(unsigned int *)AS_POINTER(saveData + 8));
}

typedef unsigned long long u64;

extern "C" {
extern const u64 g_PlayTimeUnitsPerSecond;
extern const u64 g_SecondsPerHour;
extern const u64 g_SecondsPerMinute;
extern const u64 g_PlayTimeMin;
extern const u64 g_PlayHoursMax;
extern const u64 g_PlayMinutesMax;
}

static inline u64 Clamp(u64 v, u64 lo, u64 hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

void SaveData_FormatDetail(void *self, char *out, Save *save)
{
    u64 pad[2];
    u64 *pp = pad;
    const char *full = BY_LANGUAGE(D_08A1D0A8, English_GetText(0x08A29EA4));
    const char *mid = BY_LANGUAGE(D_08A1D0E8, English_GetText(0x08A29F28));
    const char *brief = BY_LANGUAGE(D_08A1D110, English_GetText(0x08A29F60));
    REF(const char)
    sexes[2] = {
        BY_LANGUAGE(D_08A1D12C, English_GetText(0x08A29EEC)), BY_LANGUAGE(D_08A1D130, English_GetText(0x08A29EF4))};
    REF(const char) names[5] = {D_08A1D134, D_08A1D140, D_08A1D14C, D_08A1D158, D_08A1D168};
    char text[1024];
    char conv[1024];
    int len;
    char *title;
    char *src;
    char *dst;
    int hours, mins, chapter;
    char ch;
    u64 h = save->playTime / g_PlayTimeUnitsPerSecond / g_SecondsPerHour;
    int low = h < g_PlayTimeMin;
    title = save->familyName;
    if (low)
        hours = g_PlayTimeMin;
    else
        hours = g_PlayHoursMax < h ? g_PlayHoursMax : h;
    mins = Clamp(save->playTime / g_PlayTimeUnitsPerSecond % g_SecondsPerHour / g_SecondsPerMinute, g_PlayTimeMin,
        g_PlayMinutesMax);
    chapter = Var_Get(VAR_CHAPTER);
    if (!title[0] || SaveData_IsClearData()) {
        sprintf(text, brief, hours, mins);
    } else if (!chapter) {
        sprintf(text, mid, title, save->givenName, sexes[save->playerProfile], save->nickName, hours, mins);
    } else {
        int servantId = save->servantId;
        if (servantId == CHARA_SABER || servantId == CHARA_ARCHER || servantId == CHARA_CASTER ||
            servantId == CHARA_GILGAMESH || servantId == CHARA_ELIZABETH_PARTNER) {
            int nameIndex = 0;
            switch (servantId) {
            case CHARA_ARCHER:
                nameIndex = 1;
                break;
            case CHARA_CASTER:
                nameIndex = 2;
                break;
            case CHARA_GILGAMESH:
                nameIndex = 3;
                break;
            case CHARA_ELIZABETH_PARTNER:
                nameIndex = 4;
                break;
            }
            sprintf(text, full, title, save->givenName, sexes[save->playerProfile], save->nickName, save->servantLevel,
                names[nameIndex], hours, mins);
        } else {
            sprintf(text, mid, title, save->givenName, sexes[save->playerProfile], save->nickName, hours, mins);
        }
    }
    src = text;
    dst = conv;
    sceVfpuMemset((unsigned char *)conv, 0, 1024);
    for (ch = *src; ch;) {
        if ((ch & 0xFF) < 0x80) {
            *dst++ = ch;
            ch = *++src;
        } else {
            GlyphMap_GetUtf8((Addr)((char *)&g_GlyphMap1), (unsigned char)ch << 8 | (unsigned char)src[1], dst, &len);
            if (len == 1)
                src++;
            else
                src += 2;
            ch = *src;
            dst += len;
        }
    }
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)conv, 1024);
}

typedef struct Pair {
    int id;
    REF(const char) name;
} Pair;

extern "C" {
extern Pair g_SaveTitleNames[86];
extern const Pair D_08A1C588[86];
}

void SaveData_FormatTitle(Addr unused, char *out, void *save)
{
    const char *fc, *fa, *fb, *fd;
    REF(const char) names[9];
    char buf[0x80];
    char conv[0x80];
    int len;
    int chapter, i, found, id;
    const char *name;
    char *src, *dst;
    int ch;
    if (!g_SaveTitleNamesReady) {
        g_SaveTitleNamesReady = 1;
        for (i = 0; i < 86; i++)
            g_SaveTitleNames[i] = D_08A1C588[i];
    }
    fa = D_08A1D190;
    fb = D_08A1D198;
    fc = "%s";
    fd = D_08A1D1A8;
    names[0] = D_08A1D1B0;
    names[1] = BY_LANGUAGE(D_08A1D1BC, English_GetText(0x08A29EFC));
    names[2] = BY_LANGUAGE(D_08A1D1C4, English_GetText(0x08A29F88));
    names[3] = BY_LANGUAGE(D_08A1D1CC, English_GetText(0x08A29F94));
    names[4] = BY_LANGUAGE(D_08A1D1D4, English_GetText(0x08A29FA0));
    names[5] = BY_LANGUAGE(D_08A1D1DC, English_GetText(0x08A29FAC));
    names[6] = BY_LANGUAGE(D_08A1D1E4, English_GetText(0x08A29FB8));
    names[7] = BY_LANGUAGE(D_08A1D1EC, English_GetText(0x08A29FC4));
    names[8] = BY_LANGUAGE(D_08A1D1F4, English_GetText(0x08A29FD0));
    chapter = Var_Get(VAR_CHAPTER);
    id = ((Save *)save)->checkpointArea;
    name = D_08A1D1FC;
    found = 0;
    unsigned int k = 0;
    Pair *pair = g_SaveTitleNames;
    do {
        k++;
        if (pair->id == id) {
            name = pair->name;
            found = 1;
            break;
        }
        pair++;
    } while (k < 86);
    if (SaveData_IsClearData())
        sprintf(buf, D_08A1D200);
    else if (SaveData_GetNameShift()) {
        if (chapter == 4)
            chapter = 8;
        else if (chapter == 8)
            chapter = 5;
        else if (chapter != 7)
            chapter++;
        if (((Save *)save)->startFlags & SAVE_START_NEW_GAME_PLUS)
            sprintf(buf, fd, names[chapter]);
        else
            sprintf(buf, fc, names[chapter]);
    } else {
        if (found) {
            if (((Save *)save)->startFlags & SAVE_START_NEW_GAME_PLUS)
                sprintf(buf, fb, names[chapter], name);
            else
                sprintf(buf, fa, names[chapter], name);
        } else {
            if (((Save *)save)->startFlags & SAVE_START_NEW_GAME_PLUS)
                sprintf(buf, fd, names[chapter]);
            else
                sprintf(buf, fc, names[chapter]);
        }
    }
    src = buf;
    dst = conv;
    sceVfpuMemset((unsigned char *)dst, 0, 0x80);
    while ((ch = *src) != 0) {
        if ((ch & 0xFF) < 0x80) {
            *dst = *src;
            src++;
            ch = *src;
            dst++;
            continue;
        } else {
            GlyphMap_GetUtf8(
                (Addr)((char *)&g_GlyphMap1), (short)((unsigned char)*src << 8 | (unsigned char)src[1]), dst, &len);
            if (len == 1)
                src++;
            else
                src += 2;
            dst += len;
        }
    }
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)conv, 0x80);
}

void SaveData_InitParams(SaveDialog *saveDialog, SaveDataParams *params)
{
    memset(params, 0, sizeof(SaveDataParams));
    SaveData_SetSystemParams((Addr)g_SystemDialog, (Param *)params);
    params->size = sizeof(SaveDataParams);
    params->overwriteMode = 1;
    strcpy(params->gameName, "NPJH50505");
    strcpy(params->saveName, "SYSTEM");
    params->saveNameList = g_SaveSlotNames;
    strcpy(params->fileName, "SECURE.BIN");
    params->dataBuf = saveDialog->info;
    params->dataBufSize = 0x67418;
    params->dataSize = 0x67418;
    strcpy(params->title, g_SaveTitle);
    params->parentalLevel = 8;
    memcpy(params->key, g_SaveKey, 0x10);
    params->secureVersion = 0;
    params->focus = SAVE_DATA_FOCUS_LATEST;
}

// NPJH50247 is Fate/Extra: the first game's save is read for its clear bonus.
void SaveData_InitExtraParams(SaveDialog *saveDialog, SaveDataParams *params, int mode)
{
    memset(params, 0, sizeof(SaveDataParams));
    SaveData_SetSystemParams((Addr)g_SystemDialog, (Param *)params);
    params->size = sizeof(SaveDataParams);
    params->overwriteMode = 1;
    strcpy(params->gameName, "NPJH50247");
    strcpy(params->saveName, "SYSTEM");
    params->saveNameList = g_SaveSlotNames;
    strcpy(params->fileName, "SECURE.BIN");
    strcpy(params->title, g_ExtraSaveTitle);
    params->parentalLevel = 5;
    memcpy(params->key, g_ExtraSaveKey, 0x10);
    params->secureVersion = 0;
    params->focus = SAVE_DATA_FOCUS_LATEST;
}
