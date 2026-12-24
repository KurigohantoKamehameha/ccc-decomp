extern "C" void *g_DungeonHud;
extern "C" void DungeonHud_SetMinimapEnemyFlag(void *, int, unsigned char);

extern "C" void DungeonHud_SetEnemyFlag(int a, unsigned char b)
{
    if (g_DungeonHud)
        DungeonHud_SetMinimapEnemyFlag(g_DungeonHud, a, b);
}
