extern "C" int EffectSlots_RemoveFinished(int, int, int, int);

extern "C" int FieldEffect_RemoveFinished(int a, int b, int c, int d)
{
    return EffectSlots_RemoveFinished(a, b, c, d);
}
