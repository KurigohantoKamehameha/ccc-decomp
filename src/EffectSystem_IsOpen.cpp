extern "C" int g_EffectSystem;

extern "C" int EffectSystem_IsOpen(void)
{
    if ((g_EffectSystem & 0x1) == 0) {
        return 0;
    }
    if ((g_EffectSystem & 0x4) == 0) {
        return 0;
    }
    return 0x1;
}
