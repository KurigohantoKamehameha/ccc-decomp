#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_Draw(void *, int);
extern "C" void func_088587C0(BattleHud* p0){ if (!(p0->f748 == 0)) { Layout_Draw(((char*)p0 + 480), p0->f748); } return; }
