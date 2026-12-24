extern "C" {
#include "game/battle.h"

struct Src {
    char p[0x74];
    int link;
};

int BattleEffect_GetFieldSlot(void);
Src *BattleEffect_GetField(int);

void Battle_BindFieldTint(Battle *battle)
{
    int m = BattleEffect_GetFieldSlot();
    if (m != 3) {
        Src *p = BattleEffect_GetField(m);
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
