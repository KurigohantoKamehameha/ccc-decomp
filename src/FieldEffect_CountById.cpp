extern "C" int EffectSlots_CountById(int);

extern "C" int FieldEffect_CountById(int a)
{
    return EffectSlots_CountById(a);
}
