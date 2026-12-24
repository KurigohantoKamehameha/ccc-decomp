extern "C" int EffectSlots_DeleteByKey2(int);

extern "C" void FieldEffect_DeleteByKey2(int a)
{
    EffectSlots_DeleteByKey2(a);
}
