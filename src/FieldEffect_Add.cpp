extern "C" int EffectSlots_Add(int);

extern "C" void FieldEffect_Add(int a)
{
    EffectSlots_Add(a);
}
