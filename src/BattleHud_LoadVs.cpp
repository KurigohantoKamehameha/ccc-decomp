#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"

struct Chara {
    char p[0x14];
    int id;
    char q[0x1B78];
    int skin;
};

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

extern "C" {
bool BattleEffect_IsVsLoaded(void);
int sprintf(char *, const char *, ...);
void LayoutRes_Load(char *, int, int);
void ResTable_Add(char *, int);
void TexBank_Load(char *, int, int);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_PlayMotion(Layout *, int, int, int);
void CharaId_GetVsImage(int, int *);
void BattleHud_GetHouguImages(int, int, int, int, int *, int *, int *, const char **);
extern const char s_battle_interface_vs_btl_vs_dat[1], s_battle_interface_vs_btl_vs_mob[1],
    s_battle_interface_vs_btl_vs_txb[1], s_shar_32x32_00[1], s_name_00[1], s_name_01[1], s_name_02[1], s_tarot01_00[1],
    s_tarot01_01[1], s_tarot01_02[1];
}

inline bool Ready(int k)
{
    bool r = false;
    switch (k) {
    case 0:
    case 4:
    case 5:
    case 7:
    case 8:
    case 10:
        r = true;
        break;
    }
    return r;
}

extern "C" bool BattleHud_LoadVs(BattleHud *hud)
{
    Battle *b = Battle_Get();
    if (!b)
        return false;
    bool ok = false;
    switch (b->vsType) {
    case 0:
    case 4:
    case 5:
    case 7:
    case 8:
    case 10:
        ok = true;
        break;
    }
    if (!ok || hud->vsLoaded)
        return true;
    if (!BattleEffect_IsVsLoaded())
        return false;
    char path[256];
    sprintf(path, s_battle_interface_vs_btl_vs_dat);
    LayoutRes_Load(path, 0x7DA, 1);
    sprintf(path, s_battle_interface_vs_btl_vs_mob);
    ResTable_Add(path, 0x7D2);
    sprintf(path, s_battle_interface_vs_btl_vs_txb);
    TexBank_Load(path, 0x1F8, 0);
    Layout_Setup(&hud->vsLayout, 0x7DA, 0x7D2, 0x1F8, 1, 1);
    Layout_SetPartNamed(&hud->vsLayout, s_shar_32x32_00, 0x134000C);
    if (hud->vsStep != -1)
        Layout_PlayMotion(&hud->vsLayout, hud->vsStep, 1, 0);
    int ids[2];
    for (int i = 0; i < 2; i++)
        ids[i] = -1;
    int id = -1;
    BattleUnit *u0 = At(b->units, 0);
    Chara *ch;
    if (u0 && (ch = ((Chara *)u0->actor)))
        id = ch->id;
    CharaId_GetVsImage(id, ids);
    if (ids[0] != -1)
        Layout_SetPartNamed(&hud->vsLayout, s_name_00, ids[0]);
    BattleUnit *u3 = At(b->units, 3);
    int a = -1, as = -1;

    if (u3 && ((Chara *)u3->actor)) {
        a = ((Chara *)u3->actor)->id;
        as = ((Chara *)u3->actor)->skin;
    }
    BattleUnit *u1 = At(b->units, 1);
    int c = -1, cs = -1;
    if (u1 && ((Chara *)u1->actor)) {
        c = ((Chara *)u1->actor)->id;
        cs = ((Chara *)u1->actor)->skin;
    }
    int o1 = -1, o2 = -1, o3 = -1;
    const char *n = 0;
    BattleHud_GetHouguImages(a, c, as, cs, &o1, &o2, &o3, &n);
    if (ids[0] != -1) {
        const char *name = n ? n : s_name_01;
        Layout_SetPartNamed(&hud->vsLayout, s_name_02, o1);
        Layout_SetPartNamed(&hud->vsLayout, name, o2);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_00, o3);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_01, o3);
        Layout_SetPartNamed(&hud->vsLayout, s_tarot01_02, o3);
        if (n)
            Layout_ShowPartNamed(&hud->vsLayout, s_name_01, false);
        else
            Layout_ShowPartNamed(&hud->vsLayout, s_name_01, true);
    }
    hud->vsLoaded = true;
    return true;
}
