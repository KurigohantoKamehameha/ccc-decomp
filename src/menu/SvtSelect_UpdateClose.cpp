#include "game/svt_select.h"
#include "game/item_param.h"
#include "game/chara_ids.h"
#include "game/screen_state.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select_funcs.h"
#include "game/flag_funcs.h"
#include "game/servant_param_funcs.h"
#include "game/item_funcs.h"
#include "game/save_funcs.h"
#include "game/inventory_funcs.h"
#include "game/layout_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/level_funcs.h"
#include "game/story_vars.h"
extern "C" {

struct H {
    SvtSelect *p;

    H(SvtSelect *q) : p(q) {}
};

struct T {
    int flags[2];
    int items[2][2];
};

extern const ScreenStateFunc SvtSelect_UpdateMain_method;
extern const ScreenStateFunc SvtSelect_Unload_method;
int Var_Get(int);
void Var_Set(int, int);

inline int Level(int r)
{
    if (r == CHARA_SABER && Var_Get(VAR_SABER_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_SABER_CLEAR_LEVEL);
    if (r == CHARA_ARCHER && Var_Get(VAR_ARCHER_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_ARCHER_CLEAR_LEVEL);
    if (r == CHARA_CASTER && Var_Get(VAR_CASTER_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_CASTER_CLEAR_LEVEL);
    if (r == CHARA_GILGAMESH && Var_Get(VAR_GILGAMESH_CLEAR_LEVEL) > 0)
        return Var_Get(VAR_GILGAMESH_CLEAR_LEVEL);
    return 0;
}

void SvtSelect_UpdateClose(void *sArg)
{
    SvtSelect *svtSelect = (SvtSelect *)sArg;
    T t;
    switch (svtSelect->state.phase) {
    case 0:
        int r = -1;
        int *psel = &svtSelect->params.cursor;
        switch (*psel) {
        case 0:
            Layout_PlayMotion(&svtSelect->layout, 9, 1, 0);
            r = 0x11;
            break;
        case 1:
            Layout_PlayMotion(&svtSelect->layout, 10, 1, 0);
            r = 0x12;
            break;
        case 2:
            Layout_PlayMotion(&svtSelect->layout, 11, 1, 0);
            r = 0x13;
            break;
        case 3:
            Layout_PlayMotion(&svtSelect->layout, 12, 1, 0);
            r = 0x14;
            break;
        }
        if (r != -1) {
            g_Save.servantId = r;
            g_Save.servantCostume = 0;
            g_Save.chosenServantId = r;
            g_Save.chosenServantCostume = 0;
            ServantParam_Copy((ServantParam *)g_Save.servantParam, CharaParam_FindIndex(r), g_Save.servantLevel);
            Var_Set(VAR_SERVANT_ID, r);
            int lv = 0;
            if (r == CHARA_SABER && Var_Get(VAR_SABER_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_SABER_CLEAR_LEVEL);
            else if (r == CHARA_ARCHER && Var_Get(VAR_ARCHER_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_ARCHER_CLEAR_LEVEL);
            else if (r == CHARA_CASTER && Var_Get(VAR_CASTER_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_CASTER_CLEAR_LEVEL);
            else if (r == CHARA_GILGAMESH && Var_Get(VAR_GILGAMESH_CLEAR_LEVEL) > 0)
                lv = Var_Get(VAR_GILGAMESH_CLEAR_LEVEL);
            if (lv > 0) {
                g_Save.servantLevel = lv;
                Save_RecalcParams(g_Save.servantLevel);
                g_Save.nextExp = Level_GetNextExp(g_Save.servantLevel);
                Save_FillMasterMp();
                Save_FillServantHpMp();
                g_Save.totalExp = 0;
                for (int i = 1; i < lv; i++)
                    g_Save.totalExp += Level_GetNextExp(i);
            }
            t.flags[0] = 0x7B;
            t.flags[1] = 0x7F;
            t.items[0][0] = 0x190003;
            t.items[0][1] = 0x1A0003;
            t.items[1][0] = 0x190002;
            t.items[1][1] = 0x1A0002;
            for (int i = 0; i < 2; i++) {
                if (Flag_Get(t.flags[i])) {
                    int id = g_Save.playerProfile == 0 ? t.items[i][0] : t.items[i][1];
                    if (id != -1) {
                        ItemParam *it = (ItemParam *)Item_Find(id >> 16, id & 0xFFFF);
                        if (it)
                            Inventory_SetCount(it->category, it->id, 1);
                    }
                }
            }
            SvtSelect_SetPhase((ScreenState *)&svtSelect->state, 1);
        } else {
            SvtSelect_SetState((ScreenState *)&svtSelect->state, SvtSelect_UpdateMain_method, 0);
        }
        break;
    case 1:
        H h(svtSelect);
        int e = Layout_IsMotionStop(&h.p->layout);
        SvtSelect *svtSelect = h.p;
        if (e)
            SvtSelect_SetState((ScreenState *)&svtSelect->state, SvtSelect_Unload_method, 0);
        break;
    }
}
}
