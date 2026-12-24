extern "C" void *g_BattleEffectLoader;
extern "C" void Battle_RequestVsPack(void *);

extern "C" void BattleEffect_RequestVs(int arg0, int arg1, int arg2, int arg3)
{
    if (g_BattleEffectLoader)
        Battle_RequestVsPack(g_BattleEffectLoader);
}
