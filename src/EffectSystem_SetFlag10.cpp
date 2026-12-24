extern "C" int g_EffectSystem;

extern "C" void EffectSystem_SetFlag10(int p0)
{
    g_EffectSystem = ((g_EffectSystem & -17) | ((p0 & 0x1) << 4));
}
