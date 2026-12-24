extern "C" char g_EffectContext[];

extern "C" void *EffectContext_GetInverseView(void)
{
    return g_EffectContext;
}
