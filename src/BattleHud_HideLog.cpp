#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int g_LayoutHidden;
extern "C" int BattleHud_HideLogParts();
extern "C" int Layout_SetFlags(void *, int);

extern "C" int BattleHud_HideLog(BattleHud *hud)
{
    hud->logFadeState = 0;
    hud->logFadeFrame = 0;
    BattleHud_HideLogParts();
    int result = Layout_SetFlags(((char *)&hud->helpLayout), g_LayoutHidden);
    return result;
}
