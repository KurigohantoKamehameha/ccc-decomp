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

void BustTexEntry_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = -1;
    p0->id = -1;
    p0->f8 = 0;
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

void BustTex_BuildFieldPath(char *p, unsigned int size, int kind)
{
    int mode, sub;
    GetFloor(&mode, &sub);
    memset(p, 0, size);
    switch (kind) {
    case 0:
        BuildServantBustPath(p, mode, sub);
        break;
    case 1:
        sprintf(p, (const char *)BustTex_GetPath(0x69), Var_Get(VAR_SAKURA_COSTUME));
        break;
    case 2:
        sprintf(p, (const char *)BustTex_GetPath(0x50), 0);
        break;
    case 3:
        sprintf(p, (const char *)BustTex_GetPath(0x50), 1);
        break;
    case 4:
        sprintf(p, (const char *)BustTex_GetPath(0x50), 2);
        break;
    case 5:
        sprintf(p, (const char *)BustTex_GetPath(0x51), 0);
        break;
    case 6:
        sprintf(p, (const char *)BustTex_GetPath(0x51), 1);
        break;
    case 7:
        sprintf(p, (const char *)BustTex_GetPath(0x58), 0);
        break;
    case 8:
        sprintf(p, (const char *)BustTex_GetPath(0x58), 1);
        break;
    case 9:
        sprintf(p, (const char *)BustTex_GetPath(0x52), 0);
        break;
    case 10:
        sprintf(p, (const char *)BustTex_GetPath(0x52), 1);
        break;
    case 11:
        sprintf(p, "%s", BustTex_GetPath(0x81));
        break;
    case 12:
        sprintf(p, "%s", BustTex_GetPath(0x57));
        break;
    case 13:
        sprintf(p, "%s", BustTex_GetPath(0x55));
        break;
    case 14:
        sprintf(p, "%s", BustTex_GetPath(0x77));
        break;
    case 15:
        sprintf(p, "%s", BustTex_GetPath(0x7E));
        break;
    case 16:
        sprintf(p, "%s", BustTex_GetPath(0x7D));
        break;
    case 17:
        sprintf(p, "%s", BustTex_GetPath(0x7B));
        break;
    case 18:
        sprintf(p, "%s", BustTex_GetPath(0x7C));
        break;
    case 19:
        sprintf(p, "%s", BustTex_GetPath(0x72));
        break;
    case 20:
        sprintf(p, "%s", BustTex_GetPath(0x78));
        break;
    case 21:
        sprintf(p, "%s", BustTex_GetPath(0x79));
        break;
    case 22:
        sprintf(p, "%s", BustTex_GetPath(0x82));
        break;
    case 23:
        sprintf(p, "%s", BustTex_GetPath(0x65));
        break;
    case 24:
        sprintf(p, "%s", BustTex_GetPath(0x83));
        break;
    case 25:
        sprintf(p, "%s", BustTex_GetPath(0x60));
        break;
    case 26:
        sprintf(p, "%s", BustTex_GetPath(0x54));
        break;
    case 27:
        sprintf(p, "%s", BustTex_GetPath(0x61));
        break;
    case 28:
        sprintf(p, "%s", BustTex_GetPath(0x5D));
        break;
    case 29:
        sprintf(p, "%s", BustTex_GetPath(0x73));
        break;
    case 30:
        sprintf(p, "%s", BustTex_GetPath(0x74));
        break;
    case 31:
        sprintf(p, "%s", BustTex_GetPath(0x75));
        break;
    case 32:
        sprintf(p, "%s", BustTex_GetPath(0x76));
        break;
    case 33:
        sprintf(p, "%s", BustTex_GetPath(0x80));
        break;
    case 34:
        sprintf(p, "%s", BustTex_GetPath(0x59));
        break;
    case 35:
        sprintf(p, "%s", BustTex_GetPath(0x6E));
        break;
    case 36:
        sprintf(p, "%s", BustTex_GetPath(0x6B));
        break;
    case 37:
        sprintf(p, "%s", BustTex_GetPath(0x6D));
        break;
    case 38:
        sprintf(p, "%s", BustTex_GetPath(0x86));
        break;
    case 39:
        sprintf(p, "%s", BustTex_GetPath(0x6C));
        break;
    case 40:
        BuildServantCostumePath(p, mode);
    case 41:
        break;
    case 42:
        sprintf(p, "%s", BustTex_GetPath(0x96));
        break;
    case 43:
        sprintf(p, "%s", BustTex_GetPath(0x99));
        break;
    case 44:
        sprintf(p, "%s", BustTex_GetPath(0x98));
        break;
    case 45:
        sprintf(p, "%s", BustTex_GetPath(0x9A));
        break;
    case 46:
        sprintf(p, "%s", BustTex_GetPath(0x9C));
    }
}
