extern "C" int EffectPackPool_PrepareModels(int, int, int, int);

extern "C" void EffectSystem_PrepareModels(int a, int b, int c, int d)
{
    EffectPackPool_PrepareModels(a, b, c, d);
}
