#include "game/battle.h"

extern "C" int Battle_IsAutoBattle(int);
extern "C" int Battle_ShowsTurnLimit(void){ Battle* r0 = Battle_Get(); if (r0 == 0) { return 0; } if (r0->fBC <= 0) { return 0; } int r1 = Battle_IsAutoBattle(r0->fBC); if (r1 != 0) { return 0; } return 0x1; }
