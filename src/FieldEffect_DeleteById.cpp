extern "C" int EffectSlots_DeleteById(int, int, int, int);

extern "C" void FieldEffect_DeleteById(int a, int b, int c, int d)
{
    EffectSlots_DeleteById(a, b, c, d);
}
