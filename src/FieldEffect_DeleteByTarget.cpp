extern "C" int EffectSlots_DeleteByTarget(int, int, int, int);

extern "C" int FieldEffect_DeleteByTarget(int a, int b, int c, int d)
{
    return EffectSlots_DeleteByTarget(a, b, c, d);
}
