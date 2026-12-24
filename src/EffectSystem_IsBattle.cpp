extern "C" int g_EffectSystem;

extern "C" int EffectSystem_IsBattle(void)
{
    return ((unsigned int)(g_EffectSystem & 0x8) >> 3);
}
