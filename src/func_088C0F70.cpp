extern "C" void *g_DungeonHud;
extern "C" void func_088C1E30(void *, int, unsigned char);
extern "C" void func_088C0F70(int a, unsigned char b){ if (g_DungeonHud) func_088C1E30(g_DungeonHud, a, b); }
