struct S1;
struct S1 { char pad0[0x2738]; unsigned char f2738; };
extern "C" S1* g_DungeonHud;
extern "C" void DungeonHud_HideCounters(void){ if (g_DungeonHud != 0) { g_DungeonHud->f2738 = 0; return; } return; }
