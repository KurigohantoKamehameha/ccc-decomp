#include "game/battle.h"

extern "C" int BattleHud_UpdateVs(struct BattleHud *);
extern "C" int BattleHud_DrawVs(struct BattleHud *);

extern "C" int Battle_DrawVs(Battle *battle)
{
    BattleHud_UpdateVs(battle->hud);
    int result = BattleHud_DrawVs(battle->hud);
    return result;
}
