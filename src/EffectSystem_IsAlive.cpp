extern "C" int EffectLists_Contains(int, int, int, int);

extern "C" int EffectSystem_IsAlive(int a, int b, int c, int d)
{
    return EffectLists_Contains(a, b, c, d);
}
