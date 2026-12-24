extern "C" int EffectSlots_DeleteFirstByActor(int, int);

extern "C" void FieldEffect_DeleteFirstByActor(int a, int b)
{
    EffectSlots_DeleteFirstByActor(a, b);
}
