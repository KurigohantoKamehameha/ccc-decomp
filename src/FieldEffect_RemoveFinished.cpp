extern "C" int EffectSlots_RemoveFinished(int, int, int, int);

extern "C" void FieldEffect_RemoveFinished(int a, int b, int c, int d)
{
    EffectSlots_RemoveFinished(a, b, c, d);
}
