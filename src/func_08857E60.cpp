#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int g_LayoutHidden;
extern "C" int func_08858D4C();
extern "C" int Layout_SetFlags(void *, int);
extern "C" int func_08857E60(BattleHud* p0){ p0->fAD8 = 0; p0->fAD4 = 0; func_08858D4C(); int r1 = Layout_SetFlags(((char*)p0 + 1152), g_LayoutHidden); return r1; }
