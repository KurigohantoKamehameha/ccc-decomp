extern "C" int g_EffectSystem;

extern "C" int EffectSystem_IsPaused(void)
{
    return ((unsigned int)(g_EffectSystem & 0x40) >> 6);
}
