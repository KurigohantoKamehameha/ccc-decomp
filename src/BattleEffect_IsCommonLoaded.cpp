extern "C" void *g_BattleEffectLoader;
extern "C" int BattleEffectLoader_IsCommonLoaded(void *);

extern "C" int BattleEffect_IsCommonLoaded(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_IsCommonLoaded(g_BattleEffectLoader);
    return 0;
}
