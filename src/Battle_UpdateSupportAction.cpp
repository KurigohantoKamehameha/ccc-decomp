#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {


extern void *g_Camera;
int BattleUnit_IsActionDone(BattleUnit *);
void BattleHud_SetHelpText(void *, int, int);
void BattleUnit_Show(BattleUnit *, int, int, int);
void BattleUnit_Hold(BattleUnit *, int, int, int);
int Battle_CheckDown(Battle *, int);
void GameCamera_SetMode(void *, int, int);
void GameCamera_SetViewMode(void *, int, int);
void GameCamera_SetBattleMode(void *, int);
int Battle_HasRevive(Battle *);
void Battle_StartRevive(Battle *);
int Battle_HasSupportAction(Battle *);
void Battle_StartSupportAction(Battle *);
int Battle_HasExtraSkillAt(Battle *, int);
void Battle_StartExtraSkill(Battle *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int Battle_UpdateSupportAction(Battle *b)
{
    int r = 0;
    int n = 0;
    int i = 0;
    BattleUnit **units = b->units;
    for (; i < 4; i++) {
        int has = At(units, i) != 0;
        if (has) {
            BattleUnit *u = At(units, i);
            if (u->held == 0 && BattleUnit_IsActionDone(u))
                n++;
            if (u->held == -1)
                n++;
        } else
            n++;
    }
    if (n >= 4) {
        BattleHud_SetHelpText(((void *)b->hud), 0, 0);
        BattleUnit_Show(units[0], 0, 4, 0);
        BattleUnit_Show(units[0], 1, 5, 0);
        BattleUnit_Hold(units[0], 0, 0, 0);
        BattleUnit_Hold(units[0], 0, 3, 0);
        if (!Battle_CheckDown(b, 0)) {
            GameCamera_SetMode(g_Camera, 2, 0);
            GameCamera_SetViewMode(g_Camera, 1, 1);
            GameCamera_SetBattleMode(g_Camera, 4);
            b->stateFlags &= ~8;
            if (Battle_HasRevive(b)) {
                b->stateFlags |= 0x20;
                Battle_StartRevive(b);
            } else if (Battle_HasSupportAction(b)) {
                b->stateFlags |= 8;
                Battle_StartSupportAction(b);
            } else if (Battle_HasExtraSkillAt(b, b->actionIdx)) {
                b->stateFlags |= 0x100;
                Battle_StartExtraSkill(b);
            } else {
                b->stateFlags |= 1;
            }
        }
    }
    return r;
}
}
