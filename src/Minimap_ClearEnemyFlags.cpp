extern "C" char g_EnemyFlags[];
extern "C" int MinimapFlags_Clear(void *);

extern "C" int Minimap_ClearEnemyFlags(void)
{
    return MinimapFlags_Clear(g_EnemyFlags);
}
