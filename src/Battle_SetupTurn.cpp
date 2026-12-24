#include "game/battle.h"
#include "game/layout.h"
struct BattleView : Battle {
    void Show(int k);
};








extern "C" {

struct Hud;

extern void *g_Camera;
void Battle_ResetTurn(BattleView *);
void Battle_PickCmds(BattleView *, int);
int Battle_IsAutoBattle(void);
int Battle_IsKind2FPair(void);
int BattleCmd_GetMatchup(int, int);
void Battle_PlaceForTurn(BattleView *);
void BattleHud_OpenCmdPanel(Hud *, int, int, int, int);
int Layout_IsMotionStop(void *);
void BattleHud_Update(Hud *);
void Actor_SetBlinkMode(Actor *, int);
void Battle_PlaceUnits(BattleView *, int);
void GameCamera_SetMode(void *, int, int);
void BattleUnit_Show(BattleUnit *, int, int, int);
int Chara_GetKind(Actor *);
void func_08821E40(int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void BattleView::Show(int k) { Hud *h = (Hud *)hud; BattleHud_OpenCmdPanel(h, k, 1, 0, 1); }

void Battle_SetupTurn(BattleView *view)
{
    Battle_ResetTurn(view);
    Battle_PickCmds(view, 1);
    int r = Battle_IsAutoBattle();
    if (r)
    {
        if (Battle_IsKind2FPair())
        {
            for (int i = 0; 6 > i; i++)
                view->side[0].cmd[i] = BattleCmd_GetMatchup(view->side[1].cmd[i], 1);
        }
        else
            Battle_PickCmds(view, 0);
        Battle_PlaceForTurn(view);
        if (!view->turn)
        {
            BattleHud_OpenCmdPanel((Hud *)view->hud, 3, 1, 0, 1);
            while (!Layout_IsMotionStop((Hud *)view->hud))
                BattleHud_Update((Hud *)view->hud);
        }
        for (int i = 0; i < 4; i++)
        {
            bool has = At(view->units, i) != 0;
            if (has)
            {
                BattleUnit *ew = At(view->units, i);
                Actor_SetBlinkMode(ew->actor, 2);
            }
        }
    }
    else
    {
        Battle_PlaceUnits(view, 2);
        GameCamera_SetMode(g_Camera, 0xB, 0);
        BattleUnit_Show(*view->units, 1, 4, 0);
        if (!view->turn)
        {
            BattleHud_OpenCmdPanel((Hud *)view->hud, 0, 1, 0, 1);
            if (1 == Chara_GetKind(At(view->units, 1)->actor))
                func_08821E40(At(view->units, 1)->kind);
        }
        else
            BattleHud_OpenCmdPanel((Hud *)view->hud, 1, 1, 0, 1);
        for (int i = 0; i < 4; i++)
        {
            bool has = 0 != At(view->units, i);
            if (has)
            {
                BattleUnit *ew = At(view->units, i);
                Actor_SetBlinkMode(ew->actor, 0);
            }
        }
    }
}
}
