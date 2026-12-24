extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffectLoader_GetField(int, int, int);

extern "C" int BattleEffect_GetField(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return 0;
    }
    int result = BattleEffectLoader_GetField(g_BattleEffectLoader, p0, p0);
    return result;
}
