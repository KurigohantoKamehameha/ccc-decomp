extern "C" {
#include "game/battle.h"
extern int BattleUnit_Mp(int);
extern int Chara_GetMaxMp(int);

float BattleUnit_MpPercent(int index)
{
    Battle *b = Battle_Get();
    if (b) {
        BattleUnit *u = Battle_UnitAt(b->units, index);
        if (u) {
            int id = (int)u->actor;
            int hp = BattleUnit_Mp(index);
            if (hp <= 0 || Chara_GetMaxMp(id) <= 0)
                return 0.0f;
            return (float)hp / (float)Chara_GetMaxMp(id) * 100.0f;
        }
    }
    return 0.0f;
}
}
