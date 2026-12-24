extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffectLoader_RestoreFieldBloom(int, int, int);

extern "C" void BattleEffect_RestoreFieldBloom(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_RestoreFieldBloom(g_BattleEffectLoader, p0, p0);
}
