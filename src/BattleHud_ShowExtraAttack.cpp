#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_Update(void *);

extern "C" void BattleHud_ShowExtraAttack(BattleHud *hud)
{
    hud->evenVisible = 2;
    Layout_PlayMotion(((char *)&hud->evenLayout), 0x15, 1, 0);
    Layout_Update(((char *)&hud->evenLayout));
}
