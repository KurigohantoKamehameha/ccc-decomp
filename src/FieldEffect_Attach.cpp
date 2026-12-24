extern "C" int EffectSlots_Attach(int, int, int, int);

extern "C" int FieldEffect_Attach(int a, int b, int c, int d)
{
    return EffectSlots_Attach(a, b, c, d);
}
