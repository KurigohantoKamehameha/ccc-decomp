extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

float BattleUnit_MpPercent(int index)
{
    Battle *b = Battle_Get();
    if (b) {
        BattleUnit *u = Battle_UnitAt(b->units, index);
        if (u) {
            int id = (int)u->actor;
            int hp = BattleUnit_Mp(index);
            if (hp <= 0 || Chara_GetMaxMp((Actor *)id) <= 0)
                return 0.0f;
            return (float)hp / (float)Chara_GetMaxMp((Actor *)id) * 100.0f;
        }
    }
    return 0.0f;
}
}
