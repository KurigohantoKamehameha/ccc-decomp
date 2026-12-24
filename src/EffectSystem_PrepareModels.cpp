extern "C" int EffectPackPool_PrepareModels(int, int, int, int);

extern "C" int EffectSystem_PrepareModels(int a, int b, int c, int d)
{
    return EffectPackPool_PrepareModels(a, b, c, d);
}
