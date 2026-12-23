#include "game/battle.h"

extern "C" int Battle_IsAutoBattle(void){ Battle* r0 = Battle_Get(); if (r0 == 0) { return 0; } if ((r0->flags & 0x40) == 0) { return 0; } return 0x1; }
