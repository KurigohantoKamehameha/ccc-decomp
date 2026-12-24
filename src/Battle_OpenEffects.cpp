extern "C" int EffectSystem_OpenBattle(int);

extern "C" void Battle_OpenEffects(int a)
{
    EffectSystem_OpenBattle(a);
}
