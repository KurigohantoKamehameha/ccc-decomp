extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_UpdateUnitPacks(void *);

extern "C" void BattleEffect_UpdateUnitPacks(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_UpdateUnitPacks(g_BattleEffectLoader);
}
