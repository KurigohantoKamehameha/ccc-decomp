extern "C" int D_08A29400;
extern "C" int DungeonDamage_Add(int, int, int, int, int, int, int, int);
extern "C" void DungeonDamage_Show(int p0, int p1, int p2, int p3, int p4){ if (D_08A29400 == 0) { return; } DungeonDamage_Add(D_08A29400, p0, p1, p2, p3, p4, p2, p3); return; }
