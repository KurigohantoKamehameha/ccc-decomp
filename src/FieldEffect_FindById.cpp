extern "C" int EffectSlots_FindById(int, int, int, int);

extern "C" int FieldEffect_FindById(int a, int b, int c, int d)
{
    return EffectSlots_FindById(a, b, c, d);
}
