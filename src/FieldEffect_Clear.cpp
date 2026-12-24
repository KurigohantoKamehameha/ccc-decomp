extern "C" int EffectSlots_Clear(int, int, int, int);

extern "C" int FieldEffect_Clear(int a, int b, int c, int d)
{
    return EffectSlots_Clear(a, b, c, d);
}
