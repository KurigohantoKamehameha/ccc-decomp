extern "C" int EffectSystem_OpenBattle(int, int, int, int);

extern "C" void Battle_OpenEffects(int a, int b, int c, int d)
{
    EffectSystem_OpenBattle(a, b, c, d);
}
