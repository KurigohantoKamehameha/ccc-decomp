#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_Draw(void *, int);
extern "C" void BattleHud_DrawEven(BattleHud* p0){ if (!(p0->evenVisible == 0)) { Layout_Draw(((char*)p0 + 480), p0->evenVisible); } return; }
