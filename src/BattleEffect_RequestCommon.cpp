extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_RequestCommon(void *);

extern "C" void BattleEffect_RequestCommon(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_RequestCommon(g_BattleEffectLoader);
}
