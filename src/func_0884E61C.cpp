extern "C" {
#include "game/battle.h"
struct Src { char p[0x74]; int f74; };
int func_0883CD00(void);
Src *func_0883CC1C(int);
void func_0884E61C(Battle *battle)
{
    int m = func_0883CD00();
    if (m != 3) {
        Src *p = func_0883CC1C(m);
        if (p) {
            for (int i = 0; i < 4; ++i) {
                int has = Battle_UnitAt(battle->units, i) != 0;
                if (has) {
                    BattleUnit *unit = Battle_UnitAt(battle->units, i);
                    *(int *)((char *)unit + 0x1380) = p->f74;
                }
            }
        }
    }
}
}
