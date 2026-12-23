extern "C" {
#include "game/battle.h"
extern int BattleUnit_Hp(int);
extern int Chara_GetHp(int);

float BattleUnit_HpPercent(int i)
{
    Battle *b = Battle_Get();
    if (b) {
        BattleUnit *u = Battle_UnitAt(b->units, i);
        if (u) {
            int id = (int)u->actor;
            int hp = BattleUnit_Hp(i);
            if (hp <= 0 || Chara_GetHp(id) <= 0) return 0.0f;
            return (float)hp / (float)Chara_GetHp(id) * 100.0f;
        }
    }
    return 0.0f;
}

}
