#include "game/bust_tex_entry_funcs.h"
#include "game/bust_tex_funcs.h"
#include "game/bust_tex_globals.h"
#include "game/chara_ids.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/save.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"

struct S1 {
    int f0;
    int id;
    int f8;
};

void BustTexEntry_Ctor(void *entryArg)
{
    S1 *entry = (S1 *)entryArg;
    entry->f0 = -1;
    entry->id = -1;
    entry->f8 = 0;
}

struct R0 {
    int a, id;
    char b, c, d, e;
};

extern "C" {
extern const R0 g_BustTextures[43];

R0 BustTex_FindById(int id, int unused)
{
    R0 r;
    BustTexEntry_Ctor(&r);
    for (unsigned int i = 0; i < 43; i++) {
        if (g_BustTextures[i].id == id) {
            r = g_BustTextures[i];
            break;
        }
    }
    return r;
}
}

int BustTex_FindIdByPath(const char *s)
{
    char b[0x100];
    int r = -1;
    memset(b, 0, 0xFF);
    Path_StripExt(s, b);
    Path_GetFileName(b, b);
    for (unsigned i = 0; i < 0x6E; i++) {
        if (strcmp(b, g_BustNames[i].name) == 0) {
            r = g_BustNames[i].id;
            break;
        }
    }
    return r;
}

int BustTex_FindVariantByPath(const char *name)
{
    char buf[255];
    int result = -1;
    unsigned int i;
    memset(buf, 0, 255);
    Path_StripExt(name, buf);
    Path_GetFileName(buf, buf);
    i = 0;
    const BustName *entry = g_BustNames;
    do {
        int different = strcmp(buf, entry->name);
        ++i;
        if (!different) {
            result = entry->x;
            break;
        }
        ++entry;
    } while (i < 110);
    return result;
}

static inline void GetFloor(int *mode, int *sub)
{
    if (g_Save.servantId == CHARA_ELIZABETH_PARTNER) {
        *mode = g_Save.chosenServantId;
        *sub = g_Save.chosenServantCostume;
    } else {
        *mode = g_Save.servantId;
        *sub = g_Save.servantCostume;
    }
}

static inline void BuildServantBustPath(char *p, const int &mode, const int &sub)
{
    if (mode == 17) {
        sprintf(p, (const char *)BustTex_GetPath(0x5A), sub);
    } else if (mode == 18) {
        sprintf(p, (const char *)BustTex_GetPath(0x5B), sub);
    } else if (mode == 19) {
        sprintf(p, (const char *)BustTex_GetPath(0x5C), sub);
    } else {
        sprintf(p, (const char *)BustTex_GetPath(0x7F), sub);
    }
}

static inline void BuildServantCostumePath(char *p, int &mode)
{
    mode = g_Save.servantId;
    if (mode == 17) {
        sprintf(p, "chr/%s/0005_%d.mob.txb", "ner", g_Save.servantCostume);
    } else if (mode == 18) {
        sprintf(p, "chr/%s/0005_%d.mob.txb", "emi", g_Save.servantCostume);
    } else if (mode == 19) {
        sprintf(p, "chr/%s/0005_%d.mob.txb", "tam", g_Save.servantCostume);
    } else {
        sprintf(p, "chr/%s/0005_%d.mob.txb", "gil", g_Save.servantCostume);
    }
}

#define PATH_ROW(kind, id)                                                                                             \
    case kind:                                                                                                         \
        sprintf(path, "%s", BustTex_GetPath(id));                                                                      \
        break;
#define VARIANT_ROW(kind, id, variant)                                                                                 \
    case kind:                                                                                                         \
        sprintf(path, (const char *)BustTex_GetPath(id), variant);                                                     \
        break;

void BustTex_BuildFieldPath(char *path, unsigned int size, int kind)
{
    int area, floor;
    GetFloor(&area, &floor);
    memset(path, 0, size);
    switch (kind) {
    case 0:
        BuildServantBustPath(path, area, floor);
        break;
    case 1:
        sprintf(path, (const char *)BustTex_GetPath(0x69), Var_Get(VAR_SAKURA_COSTUME));
        break;
        VARIANT_ROW(2, 0x50, 0)
        VARIANT_ROW(3, 0x50, 1)
        VARIANT_ROW(4, 0x50, 2)
        VARIANT_ROW(5, 0x51, 0)
        VARIANT_ROW(6, 0x51, 1)
        VARIANT_ROW(7, 0x58, 0)
        VARIANT_ROW(8, 0x58, 1)
        VARIANT_ROW(9, 0x52, 0)
        VARIANT_ROW(10, 0x52, 1)
        PATH_ROW(11, 0x81)
        PATH_ROW(12, 0x57)
        PATH_ROW(13, 0x55)
        PATH_ROW(14, 0x77)
        PATH_ROW(15, 0x7E)
        PATH_ROW(16, 0x7D)
        PATH_ROW(17, 0x7B)
        PATH_ROW(18, 0x7C)
        PATH_ROW(19, 0x72)
        PATH_ROW(20, 0x78)
        PATH_ROW(21, 0x79)
        PATH_ROW(22, 0x82)
        PATH_ROW(23, 0x65)
        PATH_ROW(24, 0x83)
        PATH_ROW(25, 0x60)
        PATH_ROW(26, 0x54)
        PATH_ROW(27, 0x61)
        PATH_ROW(28, 0x5D)
        PATH_ROW(29, 0x73)
        PATH_ROW(30, 0x74)
        PATH_ROW(31, 0x75)
        PATH_ROW(32, 0x76)
        PATH_ROW(33, 0x80)
        PATH_ROW(34, 0x59)
        PATH_ROW(35, 0x6E)
        PATH_ROW(36, 0x6B)
        PATH_ROW(37, 0x6D)
        PATH_ROW(38, 0x86)
        PATH_ROW(39, 0x6C)
    case 40:
        BuildServantCostumePath(path, area);
    case 41:
        break;
        PATH_ROW(42, 0x96)
        PATH_ROW(43, 0x99)
        PATH_ROW(44, 0x98)
        PATH_ROW(45, 0x9A)
        PATH_ROW(46, 0x9C)
    }
}

#undef PATH_ROW
#undef VARIANT_ROW
