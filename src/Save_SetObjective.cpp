#include "game/save.h"
struct S1;
struct S1 { char pad0[0x84]; int f84; };
extern "C" void Save_SetObjective(int p0){ g_Save.objective = p0; }
