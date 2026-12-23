#include "game/battle.h"

extern "C" int func_0884BA5C(int);
extern "C" int func_0884BFF0(void){ Battle* r0 = Battle_Get(); if (r0 == 0) { return 0; } if (r0->fBC <= 0) { return 0; } int r1 = func_0884BA5C(r0->fBC); if (r1 != 0) { return 0; } return 0x1; }
