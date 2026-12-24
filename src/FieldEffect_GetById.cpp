extern "C" int EffectSlots_GetById(int, int, int, int);

extern "C" int FieldEffect_GetById(int a, int b, int c, int d)
{
    return EffectSlots_GetById(a, b, c, d);
}
