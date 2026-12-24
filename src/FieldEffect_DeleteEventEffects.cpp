extern "C" int EffectSlots_DeleteEventEffects();

extern "C" int FieldEffect_DeleteEventEffects(void)
{
    return EffectSlots_DeleteEventEffects();
}
