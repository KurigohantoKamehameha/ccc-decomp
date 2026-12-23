#include "game/save.h"
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" void Save_SetDifficulty(int p0){ if (p0 < 0) { return; } if ((p0 < 3) == 0) { return; } g_Save.config.difficulty = p0; return; }
