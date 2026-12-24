#include "game/battle_hud.h"

extern "C" int ServantSkill_GetNew();
extern "C" void BattleHud_CheckNewSkill(BattleHud* p0){ int r0 = ServantSkill_GetNew(); if (r0 != -1) { p0->newSkill = r0; } else {  } return; }
