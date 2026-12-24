extern "C" int EffectSlots_Delete(int, int, int, int);

extern "C" int FieldEffect_Delete(int a, int b, int c, int d)
{
    return EffectSlots_Delete(a, b, c, d);
}
