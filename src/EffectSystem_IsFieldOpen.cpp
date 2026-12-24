extern "C" int g_EffectSystem;

extern "C" int EffectSystem_IsFieldOpen(void)
{
    return ((unsigned int)(g_EffectSystem & 0x4) >> 2);
}
