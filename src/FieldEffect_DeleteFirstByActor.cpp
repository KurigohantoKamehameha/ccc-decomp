extern "C" int EffectSlots_DeleteFirstByActor(int, int, int, int);

extern "C" int FieldEffect_DeleteFirstByActor(int a, int b, int c, int d)
{
    return EffectSlots_DeleteFirstByActor(a, b, c, d);
}
