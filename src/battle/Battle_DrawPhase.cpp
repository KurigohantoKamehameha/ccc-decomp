#include "game/battle_funcs.h"
#include "game/battle.h"

extern "C" {

void Battle_DrawPhase(Battle *battle)
{
    switch (battle->phase) {
    case 0:
        return;
    case 1:
        Battle_DrawVs(battle);
        return;
    case 2:
        Battle_DrawPhase2(battle);
        return;
    case 3:
        Battle_DrawPhase3(battle);
        return;
    case 4:
        Battle_DrawPhase4(battle);
        return;
    case 5:
        Battle_DrawPhase5(battle);
        return;
    case 6:
        Battle_DrawPhase6(battle);
        return;
    case 7:
        Battle_DrawPhase7(battle);
        return;
    case 8:
        Battle_DrawPhase8(battle);
        return;
    case 9:
        Battle_DrawPhase9(battle);
        break;
    }
}
}
