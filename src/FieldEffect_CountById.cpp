extern "C" int EffectSlots_CountById(int, int, int, int);

extern "C" int FieldEffect_CountById(int a, int b, int c, int d)
{
    return EffectSlots_CountById(a, b, c, d);
}
