extern "C" void *g_BattleEffectLoader;
extern "C" void Battle_RequestVsPack(void *);

extern "C" void BattleEffect_RequestVs(void)
{
    if (g_BattleEffectLoader)
        Battle_RequestVsPack(g_BattleEffectLoader);
}
