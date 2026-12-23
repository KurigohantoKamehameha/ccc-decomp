#include "game/save.h"
struct O { char p[0xC]; int fC; };
int FieldStatus_GetFlags(void);
int Actor_GetFieldSpeed(struct O *o){ if (g_GameState.flags & 0x40) { if (o->fC == 0 || o->fC == 1) { if (FieldStatus_GetFlags() & 2) return 0x180; } } return 0x100; }
