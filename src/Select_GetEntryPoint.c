#include "game/funcs.h"
struct O { char p[0xB4]; int fB4; };
int Select_GetEntryPoint(struct O *o){ switch (o->fB4) { case 0: return 4; case 1: return 0; case 2: return 1; case 3: return Flag_Get(0x2A) == 0; case 4: return 1; } return 0; }
