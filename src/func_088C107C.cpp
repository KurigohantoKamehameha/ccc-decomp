struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* g_DungeonHud;
extern "C" int Mob_Play(int, int, int, int);
extern "C" void func_088C107C(void){ if (g_DungeonHud == 0) { return; } Mob_Play(g_DungeonHud->f48, -1, 0x3, 0); return; }
