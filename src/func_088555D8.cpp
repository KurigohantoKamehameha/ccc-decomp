extern "C" {
#include "game/battle.h"
extern int func_08855508(int);
extern int func_08827128(int);

float func_088555D8(int i)
{
    Battle *b = Battle_Get();
    if (b) {
        BattleUnit *u = Battle_UnitAt(b->units, i);
        if (u) {
            int id = u->id;
            int hp = func_08855508(i);
            if (hp <= 0 || func_08827128(id) <= 0) return 0.0f;
            return (float)hp / (float)func_08827128(id) * 100.0f;
        }
    }
    return 0.0f;
}

}
