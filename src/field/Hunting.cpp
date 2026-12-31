#include "game/hunting_funcs.h"
#include "game/hunting_get.h"
#include "game/hunting_get_globals.h"
#include "game/hunting_hud_funcs.h"
#include "game/hunting_hud_globals.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/new_size.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"

GLOBAL_INLINE void *operator new(NewSize size)
{
    return Mem_New(size);
}

struct Hunt {
    char d[0x4C];

    Hunt() { HuntingHud_Ctor((HuntingHud *)this); }
};

static inline int Kind(void)
{
    int i, j;
    for (i = 0; i < sizeof(((int *)g_HuntingAreas)) / sizeof(((int *)g_HuntingAreas)[0]); i++)
        if (((int *)g_HuntingAreas)[i] != -1 && ((int *)g_HuntingAreas)[i] == g_GameState.area)
            return 1;
    for (j = 0; j < sizeof(((int *)g_HuntingAreas2)) / sizeof(((int *)g_HuntingAreas2)[0]); j++)
        if (((int *)g_HuntingAreas2)[j] != -1 && ((int *)g_HuntingAreas2)[j] == g_GameState.area)
            return 2;
    return 0;
}

void Hunting_LoadAssets(void)
{
    Vec3WA v;
    Vec3WA *pv = &v;
    v.x = 240.0f;
    v.y = 136.0f;
    v.z = 0.0f;
    if (Kind())
        TexBank_Load("interface/hunting/hunting_01.txb", 0x100, 0);
    g_HuntingHud = (HuntingHud *)(new Hunt);
    HuntingHud_Start(g_HuntingHud);
}

void Hunting_RequestPack(int index)
{
    if (!((index < 2) == 0)) {
        if (!(index < 0)) {
            Pak_Request((const char *)("pack/hunting_get"), 0, -1, 0, 0);
            return;
        }
        return;
    }
    if (!((index < 4) == 0)) {
        Pak_Request((const char *)("pack/hunting_title"), 0, -1, 0, 0);
        return;
    }
}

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
        TexBank_Load("interface/hunting/hunting_get.txb", 0x101, 0);
        LayoutRes_Load("interface/hunting/hunting_get_all.dat", 0x4C, (int)1);
        ResTable_Add("interface/hunting/hunting_get.mob", 0x23);
        break;
    case 2:
    case 3:
        TexBank_Load("interface/hunting/hunting_title.txb", 0x101, 0);
        LayoutRes_Load("interface/hunting/hunting_title_all.dat", 0x4C, (int)1);
        ResTable_Add("interface/hunting/hunting_title.mob", 0x23);
        huntingGet->flags |= HUNTING_GET_IS_TITLE;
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
        part = Mob_FindPart(huntingGet->mob->layout, "shar_32x32_00");
        if (part != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, part, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, part, 0, 0x134000C);
        }
        part = Mob_FindPart(huntingGet->mob->layout, "shar_32x32_01");
        if (part != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, part, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, part, 0, 0x134000C);
        }
        break;
    case 2:
    case 3: {
        int part = Mob_FindPart(huntingGet->mob->layout, "shar_32x32");
        if (part != -1) {
            Mob_SetPartFrame(huntingGet->mob->layout, part, 0x134);
            Mob_SetPartImage(huntingGet->mob->layout, part, 0, 0x134000C);
        }
        break;
    }
    }
}
