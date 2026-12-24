extern "C" int EffectSlots_CountByActor(int);

extern "C" int FieldEffect_CountByActor(int a)
{
    return EffectSlots_CountByActor(a);
}
