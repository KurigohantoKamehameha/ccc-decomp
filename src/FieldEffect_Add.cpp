extern "C" int EffectSlots_Add(int, int, int, int);

extern "C" int FieldEffect_Add(int a, int b, int c, int d)
{
    return EffectSlots_Add(a, b, c, d);
}
