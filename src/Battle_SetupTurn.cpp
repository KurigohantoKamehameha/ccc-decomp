#include "game/battle.h"
#include "game/layout.h"
#include "game/actor_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/layout_funcs.h"
#include "game/camera_globals.h"

struct BattleView : Battle {
    void Show(int k);
};

extern "C" {
struct Hud;

void func_08821E40(int);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline void BattleView::Show(int k)
{
    Hud *h = (Hud *)hud;
    BattleHud_OpenCmdPanel((BattleHud *)h, k, 1, 0, 1);
}

void Battle_SetupTurn(BattleView *view)
{
    Battle_ResetTurn(view);
    Battle_PickCmds(view, 1);
    int r = Battle_IsAutoBattle();
    if (r) {
        if (Battle_IsKind2FPair()) {
            for (int i = 0; 6 > i; i++)
                view->side[0].cmd[i] = BattleCmd_GetMatchup(view->side[1].cmd[i], 1);
        } else
            Battle_PickCmds(view, 0);
        Battle_PlaceForTurn(view);
        if (!view->turn) {
            BattleHud_OpenCmdPanel((BattleHud *)((Hud *)view->hud), 3, 1, 0, 1);
            while (!Layout_IsMotionStop((Layout *)((Hud *)view->hud)))
                BattleHud_Update((BattleHud *)((Hud *)view->hud));
        }
        for (int i = 0; i < 4; i++) {
            bool has = At(view->units, i) != 0;
            if (has) {
                BattleUnit *ew = At(view->units, i);
                Actor_SetBlinkMode(ew->actor, 2);
            }
        }
    } else {
        Battle_PlaceUnits(view, 2);
        GameCamera_SetMode((GameCamera *)g_Camera, 0xB, 0);
        BattleUnit_Show(*view->units, 1, 4, 0);
        if (!view->turn) {
            BattleHud_OpenCmdPanel((BattleHud *)((Hud *)view->hud), 0, 1, 0, 1);
            if (1 == Chara_GetKind(At(view->units, 1)->actor))
                func_08821E40(At(view->units, 1)->kind);
        } else
            BattleHud_OpenCmdPanel((BattleHud *)((Hud *)view->hud), 1, 1, 0, 1);
        for (int i = 0; i < 4; i++) {
            bool has = 0 != At(view->units, i);
            if (has) {
                BattleUnit *ew = At(view->units, i);
                Actor_SetBlinkMode(ew->actor, 0);
            }
        }
    }
}
}
