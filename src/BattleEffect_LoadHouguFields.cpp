extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_LoadHouguFields(void *);

extern "C" void BattleEffect_LoadHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_LoadHouguFields(g_BattleEffectLoader);
}
