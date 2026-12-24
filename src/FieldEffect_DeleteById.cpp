extern "C" int EffectSlots_DeleteById(int, int, int, int);

extern "C" int FieldEffect_DeleteById(int a, int b, int c, int d)
{
    return EffectSlots_DeleteById(a, b, c, d);
}
