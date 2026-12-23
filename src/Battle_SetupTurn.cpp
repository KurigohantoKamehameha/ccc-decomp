#include "game/battle.h"
#include "game/layout.h"

extern "C" {

struct Hud;
struct BattleView : Battle {
    void Show(int k);
};
extern void *g_Camera;
void func_0884EDE8(BattleView *);
void Battle_PickCmds(BattleView *, int);
int func_0884BA5C(void);
int func_0884BAA8(void);
int BattleCmd_GetMatchup(int, int);
void func_0884D0E4(BattleView *);
void func_08856B94(Hud *, int, int, int, int);
int Layout_IsMotionStop(void *);
void func_0885A218(Hud *);
void Actor_SetBlinkMode(Actor *, int);
void func_0884FA20(BattleView *, int);
void GameCamera_SetMode(void *, int, int);
void func_088673F8(BattleUnit *, int, int, int);
int Chara_GetKind(Actor *);
void func_08821E40(int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void BattleView::Show(int k) { Hud *h = (Hud *)hud; func_08856B94(h, k, 1, 0, 1); }

void Battle_SetupTurn(BattleView *b)
{
    func_0884EDE8(b);
    Battle_PickCmds(b, 1);
    int r = func_0884BA5C();
    if (r)
    {
        if (func_0884BAA8())
        {
            for (int i = 0; 6 > i; i++)
                b->side[0].cmd[i] = BattleCmd_GetMatchup(b->side[1].cmd[i], 1);
        }
        else
            Battle_PickCmds(b, 0);
        func_0884D0E4(b);
        if (!b->turn)
        {
            func_08856B94((Hud *)b->hud, 3, 1, 0, 1);
            while (!Layout_IsMotionStop((Hud *)b->hud))
                func_0885A218((Hud *)b->hud);
        }
        for (int i = 0; i < 4; i++)
        {
            bool has = At(b->units, i) != 0;
            if (has)
            {
                BattleUnit *ew = At(b->units, i);
                Actor_SetBlinkMode(ew->actor, 2);
            }
        }
    }
    else
    {
        func_0884FA20(b, 2);
        GameCamera_SetMode(g_Camera, 0xB, 0);
        func_088673F8(*b->units, 1, 4, 0);
        if (!b->turn)
        {
            func_08856B94((Hud *)b->hud, 0, 1, 0, 1);
            if (1 == Chara_GetKind(At(b->units, 1)->actor))
                func_08821E40(At(b->units, 1)->kind);
        }
        else
            func_08856B94((Hud *)b->hud, 1, 1, 0, 1);
        for (int i = 0; i < 4; i++)
        {
            bool has = 0 != At(b->units, i);
            if (has)
            {
                BattleUnit *ew = At(b->units, i);
                Actor_SetBlinkMode(ew->actor, 0);
            }
        }
    }
}
}
