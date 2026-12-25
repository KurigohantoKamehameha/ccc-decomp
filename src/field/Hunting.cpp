#include "game/hunting_funcs.h"
#include "game/hunting_get_globals.h"
#include "game/hunting_hud_funcs.h"
#include "game/hunting_hud_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char D_089BBFF8[1];
extern char D_089BC088[1];
extern char D_089BC0AC[1];
extern char D_089BC0D4[1];
extern char D_089BC0F8[1];
extern char D_089BC11C[1];
extern char D_089BC144[1];
extern char D_089BC168[1];
extern char D_089BC178[1];
extern char D_089BC188[1];
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct Hunt {
    char d[0x4C];

    Hunt() { HuntingHud_Ctor(this); }
};

struct V {
    float x, y, z, w;

    V(float a, float b, float c) : x(a), y(b), z(c) {}
};

static inline int Kind(void)
{
    int i, j;
    for (i = 0; i < sizeof(((int *)D_089BBFF0)) / sizeof(((int *)D_089BBFF0)[0]); i++)
        if (((int *)D_089BBFF0)[i] != -1 && ((int *)D_089BBFF0)[i] == g_GameState.area)
            return 1;
    for (j = 0; j < sizeof(((int *)D_089BBFF4)) / sizeof(((int *)D_089BBFF4)[0]); j++)
        if (((int *)D_089BBFF4)[j] != -1 && ((int *)D_089BBFF4)[j] == g_GameState.area)
            return 2;
    return 0;
}

void Hunting_LoadAssets(void)
{
    V v(240.0f, 136.0f, 0.0f);
    if (Kind())
        TexBank_Load(D_089BBFF8, 0x100, 0);
    g_HuntingHud = (HuntingHud *)(new Hunt);
    HuntingHud_Start((int)g_HuntingHud);
}

void Hunting_RequestPack(int index)
{
    if (!((index < 2) == 0)) {
        if (!(index < 0)) {
            Pak_Request((const char *)(&D_089BC030), 0, -1, 0, 0);
            return;
        }
        return;
    }
    if (!((index < 4) == 0)) {
        Pak_Request((const char *)(&D_089BC044), 0, -1, 0, 0);
        return;
    }
}

struct HuntingGet {
    char p[0x48];
    struct Mob *mob;
    unsigned int flags;
    int state;
};

void Hunting_LoadAssets2(HuntingGet *huntingGet)
{
    float pos[4];
    int part;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0.0f;
    switch (huntingGet->state) {
    case 0:
    case 1:
        TexBank_Load(D_089BC088, 0x101, 0);
        LayoutRes_Load(D_089BC0AC, 0x4C, (void *)1);
        ResTable_Add(D_089BC0D4, 0x23);
        break;
    case 2:
    case 3:
        TexBank_Load(D_089BC0F8, 0x101, 0);
        LayoutRes_Load(D_089BC11C, 0x4C, (void *)1);
        ResTable_Add(D_089BC144, 0x23);
        huntingGet->flags |= 1;
        break;
    }
    Mob_MoveRootParts(LayoutRes_Get(0x4C, 1), (const Vec3A *)pos);
    Mob_SetFrame(LayoutRes_Get(0x4C, 1), 0x101);
    Mob_SetPriority(LayoutRes_Get(0x4C, 1), 0xB);
    huntingGet->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x4C, 1), -1, 0, 0);
    *huntingGet->mob->packs = 0x23;
    switch (huntingGet->state) {
    case 0:
    case 1:
        part = Mob_FindPart(huntingGet->mob->layout, D_089BC168);
        if (part != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, part, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, part, 0, 0x134000C);
        }
        part = Mob_FindPart(huntingGet->mob->layout, D_089BC178);
        if (part != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, part, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, part, 0, 0x134000C);
        }
        break;
    case 2:
    case 3: {
        int j = Mob_FindPart(huntingGet->mob->layout, D_089BC188);
        if (j != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, j, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, j, 0, 0x134000C);
        }
        break;
    }
    }
}
