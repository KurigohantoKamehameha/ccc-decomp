extern "C" void *g_BattleEffectLoader;
extern "C" int BattleEffectLoader_GetBaseFieldSlot(void *);

extern "C" int BattleEffect_GetBaseFieldSlot(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetBaseFieldSlot(g_BattleEffectLoader);
    return -1;
}
