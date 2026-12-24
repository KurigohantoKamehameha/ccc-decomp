#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int g_LayoutHidden;
extern "C" int BattleHud_HideLogParts();
extern "C" int Layout_SetFlags(void *, int);
extern "C" int BattleHud_HideLog(BattleHud* p0){ p0->logFadeState = 0; p0->logFadeFrame = 0; BattleHud_HideLogParts(); int r1 = Layout_SetFlags(((char*)p0 + 1152), g_LayoutHidden); return r1; }
