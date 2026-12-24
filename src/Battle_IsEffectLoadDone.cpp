extern "C" int BattleEffect_IsUnitPacksLoaded(int, int, int, int);

extern "C" int Battle_IsEffectLoadDone(int a, int b, int c, int d)
{
    return BattleEffect_IsUnitPacksLoaded(a, b, c, d);
}
