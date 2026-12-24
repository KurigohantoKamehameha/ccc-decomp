extern "C" {
#include "game/battle.h"
extern int Battle_IsAutoBattle(void);

int Battle_IsKind2FPair(void)
{
    Battle *b = Battle_Get();
    if (Battle_IsAutoBattle() && b) {
        BattleUnit *u[2];
        int i;
        for (i = 0; i < 2; i++)
            u[i] = Battle_UnitAt(b->units, i);
        if (u[0] && u[1] && u[0]->kind == 0x2F && u[1]->kind == 0x2F)
            return 1;
    }
    return 0;
}
}
