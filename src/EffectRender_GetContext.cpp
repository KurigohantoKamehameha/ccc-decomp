extern "C" char g_EffectRenderContext[];

extern "C" void *EffectRender_GetContext(void)
{
    return g_EffectRenderContext;
}
