extern "C" void *g_BattleEffectLoader;
extern "C" int BattleEffectLoader_IsVsLoaded(void *);

extern "C" int BattleEffect_IsVsLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsVsLoaded(g_BattleEffectLoader);
    return 0;
}
