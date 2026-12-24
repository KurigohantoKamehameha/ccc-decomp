extern "C" int EffectSlots_GetById(int, int);

extern "C" int FieldEffect_GetById(int a, int b)
{
    return EffectSlots_GetById(a, b);
}
