extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_ReopenPacks(void *);

extern "C" void BattleEffect_ReopenPacks(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_ReopenPacks(g_BattleEffectLoader);
}
