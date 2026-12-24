extern "C" int EffectSystem_OpenBattle(int, int, int, int);

extern "C" int Battle_OpenEffects(int a, int b, int c, int d)
{
    return EffectSystem_OpenBattle(a, b, c, d);
}
