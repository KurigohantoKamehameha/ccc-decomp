extern "C" int EffectSlots_CountByActor(int, int, int, int);

extern "C" int FieldEffect_CountByActor(int a, int b, int c, int d)
{
    return EffectSlots_CountByActor(a, b, c, d);
}
