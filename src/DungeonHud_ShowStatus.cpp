struct S1;
struct S1 { char pad0[0x15C]; int f15C; };
extern "C" S1* g_DungeonHud;
extern "C" void DungeonHud_ShowStatus(void){ if (g_DungeonHud == 0) { return; } g_DungeonHud->f15C = (g_DungeonHud->f15C & -5); return; }
