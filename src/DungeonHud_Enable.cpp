extern "C" int g_DungeonHud;
extern "C" int func_0890F1EC(int, int);
extern "C" void DungeonHud_Enable(void){ if (g_DungeonHud == 0) { return; } func_0890F1EC(g_DungeonHud, 0x1); return; }
