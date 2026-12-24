extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffectLoader_RequestField(int, int, int);
extern "C" void BattleEffect_RequestField(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_RequestField(g_BattleEffectLoader, p0, p0);
}
