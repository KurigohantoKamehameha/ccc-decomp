#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"
#include "game/servant_skill_funcs.h"

void BattleHud_CheckNewSkill(BattleHud *hud)
{
    int result = ServantSkill_GetNew();
    if (result != -1) {
        hud->newSkill = result;
    } else {
    }
}
