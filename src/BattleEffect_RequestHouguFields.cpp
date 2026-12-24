extern "C" void *g_BattleEffectLoader;
extern "C" void BattleEffectLoader_RequestHouguFields(void *);

extern "C" void BattleEffect_RequestHouguFields(void)
{
    if (g_BattleEffectLoader)
        BattleEffectLoader_RequestHouguFields(g_BattleEffectLoader);
}
