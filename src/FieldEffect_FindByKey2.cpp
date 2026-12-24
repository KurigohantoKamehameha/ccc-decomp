extern "C" int EffectSlots_FindByKey2(int, int, int, int);

extern "C" int FieldEffect_FindByKey2(int a, int b, int c, int d)
{
    return EffectSlots_FindByKey2(a, b, c, d);
}
