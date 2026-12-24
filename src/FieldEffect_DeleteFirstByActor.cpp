extern "C" int EffectSlots_DeleteFirstByActor(int, int, int, int);

extern "C" void FieldEffect_DeleteFirstByActor(int a, int b, int c, int d)
{
    EffectSlots_DeleteFirstByActor(a, b, c, d);
}
