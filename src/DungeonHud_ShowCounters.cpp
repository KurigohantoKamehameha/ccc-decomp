struct S1;
struct S1 { char pad0[0x2738]; unsigned char f2738; };
extern "C" S1* g_DungeonHud;
extern "C" void DungeonHud_ShowCounters(void){ if (g_DungeonHud == 0) { return; } g_DungeonHud->f2738 = 0x1; return; }
