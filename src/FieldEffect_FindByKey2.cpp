extern "C" int EffectSlots_FindByKey2(int);

extern "C" int FieldEffect_FindByKey2(int a)
{
    return EffectSlots_FindByKey2(a);
}
