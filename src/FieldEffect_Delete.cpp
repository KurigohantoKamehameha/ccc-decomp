extern "C" int EffectSlots_Delete(int);

extern "C" int FieldEffect_Delete(int a)
{
    return EffectSlots_Delete(a);
}
