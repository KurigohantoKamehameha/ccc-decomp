#include "game/funcs.h"
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* g_DungeonHud;
extern "C" void DungeonHud_PlayMotion3(void){ if (g_DungeonHud == 0) { return; } Mob_Play(g_DungeonHud->f48, -1, 0x3, 0); return; }
