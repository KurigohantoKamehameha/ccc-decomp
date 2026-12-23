struct S1;
struct S1 { char pad0[0x190]; int f190; int f194; };
extern "C" S1* g_DungeonMenu;
extern "C" void DungeonMenu_SetArea(int p0, int p1){ if (g_DungeonMenu == 0) { return; } g_DungeonMenu->f190 = p0; g_DungeonMenu->f194 = p1; return; }
