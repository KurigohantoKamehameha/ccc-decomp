extern "C" int EffectSlots_DeleteByKey2(int, int, int, int);

extern "C" void FieldEffect_DeleteByKey2(int a, int b, int c, int d)
{
    EffectSlots_DeleteByKey2(a, b, c, d);
}
