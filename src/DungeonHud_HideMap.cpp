struct S1;
struct S2;
struct S3;
struct S4;
struct S1 { char pad0[0x48]; S2* f48; char pad4C[0x110]; int f15C; };
struct S2 { char pad0[0x4]; S3* f4; };
struct S3 { char pad0[0x88]; S4* f88; };
struct S4 { char pad0[0x14A0]; int f14A0; };
extern "C" S1* g_DungeonHud;
extern "C" void DungeonHud_HideMap(void){ if (g_DungeonHud == 0) { return; } g_DungeonHud->f15C = (g_DungeonHud->f15C | 0x2); if ((g_DungeonHud->f15C & 0x8) != 0) { return; } g_DungeonHud->f48->f4->f88->f14A0 = (g_DungeonHud->f48->f4->f88->f14A0 | 0x4); return; }
