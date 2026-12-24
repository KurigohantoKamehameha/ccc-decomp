extern "C" int EffectSlots_DeleteEventEffects(int, int, int, int);

extern "C" int FieldEffect_DeleteEventEffects(int a, int b, int c, int d)
{
    return EffectSlots_DeleteEventEffects(a, b, c, d);
}
