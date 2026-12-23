#include "game/dungeon_hud.h"

struct S2;
struct S3;
struct S4;

struct S2 { char pad0[0x4]; S3* f4; };
struct S3 { char pad0[0x88]; S4* f88; };
struct S4 { char pad0[0x14A0]; int f14A0; };
extern "C" DungeonHud* g_DungeonHud;
extern "C" void DungeonHud_HideMap(void){ if (g_DungeonHud == 0) { return; } g_DungeonHud->flags = (g_DungeonHud->flags | 0x2); if ((g_DungeonHud->flags & 0x8) != 0) { return; } ((S2 *)g_DungeonHud->layout)->f4->f88->f14A0 = (((S2 *)g_DungeonHud->layout)->f4->f88->f14A0 | 0x4); return; }
