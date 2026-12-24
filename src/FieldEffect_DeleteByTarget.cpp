extern "C" int EffectSlots_DeleteByTarget(int);

extern "C" int FieldEffect_DeleteByTarget(int a)
{
    return EffectSlots_DeleteByTarget(a);
}
