extern "C" int g_BattleEffectLoader;
extern "C" int BattleEffectLoader_SetFieldSlot(int, int, int);

extern "C" void BattleEffect_SetFieldSlot(int p0)
{
    if (g_BattleEffectLoader == 0) {
        return;
    }
    BattleEffectLoader_SetFieldSlot(g_BattleEffectLoader, p0, p0);
}
