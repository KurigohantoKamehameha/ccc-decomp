#include "game/save.h"
#include "game/actor.h"
int FieldStatus_GetFlags(void);
int Actor_GetFieldSpeed(struct Actor *o){ if (g_GameState.flags & 0x40) { if (o->kind == 0 || o->kind == 1) { if (FieldStatus_GetFlags() & 2) return 0x180; } } return 0x100; }
