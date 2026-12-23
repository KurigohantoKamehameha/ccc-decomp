struct S1;
struct S1 { char pad0[0x1398]; int f1398; char pad139C[0x8]; int f13A4; };
extern "C" S1* g_DungeonHud;
extern "C" int DungeonHud_IsTalking(void){ if (!(g_DungeonHud == 0)) { if (!(g_DungeonHud->f13A4 == 0)) { return 0x1; } return g_DungeonHud->f1398; } return 0; }
