struct Vec3WA;
extern "C" int g_DungeonDamage;
extern "C" int DungeonDamage_Add(int, int, int, int, int, int, int, int);

extern "C" void DungeonDamage_Show(Vec3WA *p0, int p1, int p2, int p3, int p4)
{
    if (g_DungeonDamage == 0) {
        return;
    }
    DungeonDamage_Add(g_DungeonDamage, (int)p0, p1, p2, p3, p4, p2, p3);
    return;
}
