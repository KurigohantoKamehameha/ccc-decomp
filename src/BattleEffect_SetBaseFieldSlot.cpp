extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffectLoader_SetBaseFieldSlot(int, int, int);

extern "C" void BattleEffect_SetBaseFieldSlot(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetBaseFieldSlot(g_BattleEffectLoader, p0, p0);
}
