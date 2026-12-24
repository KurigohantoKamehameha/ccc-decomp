extern "C" void *g_BattleEffectLoader;
extern "C" int BattleEffectLoader_GetFieldSlot(void *);

extern "C" int BattleEffect_GetFieldSlot(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetFieldSlot(g_BattleEffectLoader);
    return -1;
}
