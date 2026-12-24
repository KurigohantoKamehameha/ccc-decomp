extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffectLoader_SetHouguFieldIds(int, int, int, int);

extern "C" void BattleEffect_SetHouguFieldIds(int p0, int p1)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetHouguFieldIds(g_BattleEffectLoader, p0, p1, p1);
}
