#include "game/save.h"
struct O { char p[0xC]; int fC; };
int func_08966F90(void);
int func_0881F7C0(struct O *o){ if (g_GameState.flags & 0x40) { if (o->fC == 0 || o->fC == 1) { if (func_08966F90() & 2) return 0x180; } } return 0x100; }
