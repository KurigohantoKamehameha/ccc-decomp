extern "C" int g_DungeonHud;
extern "C" int func_088C1770(int, int, int, int, int, int, int, int);
extern "C" void func_088C110C(int p0, int p1, int p2, int p3, int p4){ if (g_DungeonHud == 0) { return; } func_088C1770(g_DungeonHud, p0, p1, p2, p3, p4, p2, p3); return; }
