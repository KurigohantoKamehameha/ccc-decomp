extern "C" int EffectSlots_DeleteById(int);

extern "C" void FieldEffect_DeleteById(int a)
{
    EffectSlots_DeleteById(a);
}
