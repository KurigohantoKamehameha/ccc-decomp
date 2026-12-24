extern "C" int EffectSlots_Clear(int, int, int, int);

extern "C" void FieldEffect_Clear(int a, int b, int c, int d)
{
    EffectSlots_Clear(a, b, c, d);
}
