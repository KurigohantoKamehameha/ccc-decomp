#include "game/battle_hud.h"

extern "C" int ServantSkill_GetNew();
extern "C" void func_08858F00(BattleHud* p0){ int r0 = ServantSkill_GetNew(); if (r0 != -1) { p0->f86C = r0; } else {  } return; }
