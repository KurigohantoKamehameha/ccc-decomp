extern "C" int EffectSlots_GetByActor(int, int);

extern "C" int FieldEffect_GetByActor(int a, int b)
{
    return EffectSlots_GetByActor(a, b);
}
