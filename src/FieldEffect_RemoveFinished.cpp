extern "C" int EffectSlots_RemoveFinished();

extern "C" void FieldEffect_RemoveFinished(void)
{
    EffectSlots_RemoveFinished();
}
