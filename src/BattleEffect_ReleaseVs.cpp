extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_ReleaseVs(void *);

extern "C" void BattleEffect_ReleaseVs(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseVs(g_BattleEffectLoader);
}
