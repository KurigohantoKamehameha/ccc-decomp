#include "game/battle.h"

extern "C" int Battle_TestFlags(int p0){ Battle* r0 = Battle_Get(); if (r0 == 0) { return 0; } return ((r0->stateFlags & p0) != 0); }
