extern "C" {
#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"

struct Src {
    char p[0x74];
    int link;
};

void Battle_BindFieldTint(Battle *battle)
{
    int m = BattleEffect_GetFieldSlot();
    if (m != 3) {
        Src *p = (Src *)BattleEffect_GetField(m);
        if (p) {
            for (int i = 0; i < 4; ++i) {
                int has = Battle_UnitAt(battle->units, i) != 0;
                if (has) {
                    BattleUnit *unit = Battle_UnitAt(battle->units, i);
                    *(int *)((char *)unit + 0x1380) = p->link;
                }
            }
        }
    }
}
}
