#include "game/battle_hud.h"

extern "C" int ServantSkill_GetNew();

extern "C" void BattleHud_CheckNewSkill(BattleHud *hud)
{
    int result = ServantSkill_GetNew();
    if (result != -1) {
        hud->newSkill = result;
    } else {
    }
}
