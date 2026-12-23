#include "game/battle.h"

extern "C" int Battle_GetActionIdx(void){ Battle* r0 = Battle_Get(); if (!(r0 == 0)) { return r0->actionIdx; } return -1; }
