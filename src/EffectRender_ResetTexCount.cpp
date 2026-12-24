extern "C" unsigned char g_EffectTexCount;

extern "C" void EffectRender_ResetTexCount(void)
{
    g_EffectTexCount = 0xFF;
}
