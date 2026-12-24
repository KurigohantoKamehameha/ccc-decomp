extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffect_UpdateLoad(void *);

extern "C" void BattleEffect_UpdateCurrentLoad(void)
{
    if (g_BattleEffectLoader)
        BattleEffect_UpdateLoad(g_BattleEffectLoader);
}
