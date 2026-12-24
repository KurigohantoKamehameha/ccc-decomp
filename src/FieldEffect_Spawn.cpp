extern "C" int EffectSlots_Spawn(int);

extern "C" int FieldEffect_Spawn(int a)
{
    return EffectSlots_Spawn(a);
}
