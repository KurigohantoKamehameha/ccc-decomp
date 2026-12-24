extern "C" int EffectPackPool_PrepareModels();

extern "C" void EffectSystem_PrepareModels(void)
{
    EffectPackPool_PrepareModels();
}
