struct Vec3WA;
extern "C" int EffectSlots_SpawnAt(int, int, int, int);

extern "C" void FieldEffect_SpawnAt(int a, Vec3WA *b, int c, int d)
{
    EffectSlots_SpawnAt(a, (int)b, c, d);
}
