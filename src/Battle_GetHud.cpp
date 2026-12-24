#include "game/battle.h"
#include "game/battle_funcs.h"

BattleHud *Battle_GetHud(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    return battle->hud;
}
