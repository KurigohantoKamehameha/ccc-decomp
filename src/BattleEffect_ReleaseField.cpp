extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_ReleaseField(void *);

extern "C" void BattleEffect_ReleaseField(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseField(g_BattleEffectLoader);
}
