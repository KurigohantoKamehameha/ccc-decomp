#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {


extern void *g_Camera;
int func_088423E0(BattleUnit *);
void func_08857ABC(void *, int, int);
void func_088673F8(BattleUnit *, int, int, int);
void func_0886A2D0(BattleUnit *, int, int, int);
int func_0884F118(Battle *, int);
void GameCamera_SetMode(void *, int, int);
void GameCamera_SetViewMode(void *, int, int);
void GameCamera_SetBattleMode(void *, int);
int Battle_HasRevive(Battle *);
void Battle_StartRevive(Battle *);
int Battle_HasSupportAction(Battle *);
void func_0883B434(Battle *);
int func_0884DFA4(Battle *, int);
void func_08838DA4(Battle *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int func_088380C8(Battle *b)
{
    int r = 0;
    int n = 0;
    int i = 0;
    BattleUnit **units = b->units;
    for (; i < 4; i++) {
        int has = At(units, i) != 0;
        if (has) {
            BattleUnit *u = At(units, i);
            if (u->f138 == 0 && func_088423E0(u))
                n++;
            if (u->f138 == -1)
                n++;
        } else
            n++;
    }
    if (n >= 4) {
        func_08857ABC(((void *)b->hud), 0, 0);
        func_088673F8(units[0], 0, 4, 0);
        func_088673F8(units[0], 1, 5, 0);
        func_0886A2D0(units[0], 0, 0, 0);
        func_0886A2D0(units[0], 0, 3, 0);
        if (!func_0884F118(b, 0)) {
            GameCamera_SetMode(g_Camera, 2, 0);
            GameCamera_SetViewMode(g_Camera, 1, 1);
            GameCamera_SetBattleMode(g_Camera, 4);
            b->f32C &= ~8;
            if (Battle_HasRevive(b)) {
                b->f32C |= 0x20;
                Battle_StartRevive(b);
            } else if (Battle_HasSupportAction(b)) {
                b->f32C |= 8;
                func_0883B434(b);
            } else if (func_0884DFA4(b, b->actionIdx)) {
                b->f32C |= 0x100;
                func_08838DA4(b);
            } else {
                b->f32C |= 1;
            }
        }
    }
    return r;
}
}
