extern "C" int g_DungeonHud;
extern "C" int g_Sound;
extern "C" int func_088C1984(int);
extern "C" int func_08912B70(int, int, int);
extern "C" void func_088C0FF0(void){ if (g_DungeonHud == 0) { return; } func_088C1984(g_DungeonHud); func_08912B70(g_Sound, 0x1, 0); return; }
