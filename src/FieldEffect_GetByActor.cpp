extern "C" int EffectSlots_GetByActor(int, int, int, int);

extern "C" int FieldEffect_GetByActor(int a, int b, int c, int d)
{
    return EffectSlots_GetByActor(a, b, c, d);
}
