extern "C" int EffectSlots_FindById(int);

extern "C" int FieldEffect_FindById(int a)
{
    return EffectSlots_FindById(a);
}
