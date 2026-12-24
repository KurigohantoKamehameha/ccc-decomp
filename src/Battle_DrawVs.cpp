#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"

void Battle_DrawVs(Battle *battle)
{
    BattleHud_UpdateVs(battle->hud);
    BattleHud_DrawVs(battle->hud);
}
