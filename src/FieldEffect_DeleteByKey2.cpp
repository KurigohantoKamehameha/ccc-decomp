extern "C" int EffectSlots_DeleteByKey2(int, int, int, int);

extern "C" int FieldEffect_DeleteByKey2(int a, int b, int c, int d)
{
    return EffectSlots_DeleteByKey2(a, b, c, d);
}
