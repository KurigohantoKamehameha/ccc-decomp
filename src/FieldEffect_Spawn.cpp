extern "C" int EffectSlots_Spawn(int, int, int, int);

extern "C" int FieldEffect_Spawn(int a, int b, int c, int d)
{
    return EffectSlots_Spawn(a, b, c, d);
}
