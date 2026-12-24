extern "C" int EffectSlots_Add(int, int, int, int);

extern "C" void FieldEffect_Add(int a, int b, int c, int d)
{
    EffectSlots_Add(a, b, c, d);
}
