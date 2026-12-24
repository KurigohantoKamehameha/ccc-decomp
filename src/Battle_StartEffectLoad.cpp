extern "C" int BattleEffect_StartLoad(int, int, int, int);

extern "C" int Battle_StartEffectLoad(int a, int b, int c, int d)
{
    return BattleEffect_StartLoad(a, b, c, d);
}
