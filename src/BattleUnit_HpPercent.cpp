extern "C" {
#include "game/battle.h"
extern int BattleUnit_Hp(int);
extern int func_08827128(int);

float BattleUnit_HpPercent(int i)
{
    Battle *b = Battle_Get();
    if (b) {
        BattleUnit *u = Battle_UnitAt(b->units, i);
        if (u) {
            int id = u->id;
            int hp = BattleUnit_Hp(i);
            if (hp <= 0 || func_08827128(id) <= 0) return 0.0f;
            return (float)hp / (float)func_08827128(id) * 100.0f;
        }
    }
    return 0.0f;
}

}
