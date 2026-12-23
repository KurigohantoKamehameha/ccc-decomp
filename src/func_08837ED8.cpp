#include "game/battle.h"

extern "C" {
struct Flags { unsigned int v; void Clear(unsigned int m) { v &= ~m; } };

struct BattleView : Battle {
    void Clear(unsigned int m) { f32C &= ~m; }
};

int BattleUnit_IsActionDone(BattleUnit *);
void BattleHud_SetHelpText(struct BattleHud *, int, int);
int Battle_CheckDown(BattleView *, int);
int Battle_HasRevive(BattleView *);
void Battle_StartRevive(BattleView *);
int func_08838AF4(BattleView *);
void func_08838AFC(BattleView *);
int func_08838304(BattleView *);
void func_08838358(BattleView *);
int Battle_NextAction(BattleView *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int func_08837ED8(BattleView *b)
{
    int r = 0;
    BattleUnit *unit = At(b->units, b->f378);
    if (unit && BattleUnit_IsActionDone(unit)) {
        b->f378 = -1;
        BattleHud_SetHelpText(b->hud, 0, 0);
        if (!Battle_CheckDown(b, 0)) {
            b->Clear(4);
            b->Clear(0x80);
            if (Battle_HasRevive(b)) {
                b->f32C |= 0x20;
                Battle_StartRevive(b);
            } else if (func_08838AF4(b)) {
                b->f32C |= 0x40;
                func_08838AFC(b);
            } else if (func_08838304(b)) {
                b->f32C |= 0x10;
                func_08838358(b);
            } else
                r = Battle_NextAction(b);
        }
    }
    return r;
}
}
