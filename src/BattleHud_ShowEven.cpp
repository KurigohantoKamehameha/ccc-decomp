#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_Update(void *);

extern "C" int BattleHud_ShowEven(BattleHud *hud)
{
    hud->evenVisible = 1;
    Layout_PlayMotion(((char *)&hud->evenLayout), 1, 1, 0);
    int result = Layout_Update(((char *)&hud->evenLayout));
    return result;
}
