extern "C" void *g_BattleEffectLoader;
extern "C" int BattleEffectLoader_IsUnitPacksLoaded(void *);

extern "C" int BattleEffect_IsUnitPacksLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsUnitPacksLoaded(g_BattleEffectLoader);
    return 0;
}
