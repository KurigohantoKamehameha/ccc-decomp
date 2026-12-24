extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffect_Dtor(int, int);

extern "C" void BattleEffect_Close(void)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffect_Dtor(g_BattleEffectLoader, 3);
    g_BattleEffectLoader = 0;
}
