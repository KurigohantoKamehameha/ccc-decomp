extern "C" void *g_BattleEffectLoader;
extern "C" int BattleEffectLoader_GetFieldId(void *);

extern "C" int BattleEffect_GetFieldId(void)
{
    if (g_BattleEffectLoader)
        return BattleEffectLoader_GetFieldId(g_BattleEffectLoader);
    return -1;
}
