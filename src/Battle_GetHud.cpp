#include "game/battle.h"

extern "C" struct BattleHud *Battle_GetHud(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return battle->hud;
}
