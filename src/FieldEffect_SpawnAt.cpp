extern "C" int EffectSlots_SpawnAt(int, int, int, int);

extern "C" int FieldEffect_SpawnAt(int a, int b, int c, int d)
{
    return EffectSlots_SpawnAt(a, b, c, d);
}
