extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_ReleaseHouguFields(void *);

extern "C" void BattleEffect_ReleaseHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReleaseHouguFields(g_BattleEffectLoader);
}
