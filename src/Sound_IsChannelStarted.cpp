extern "C" unsigned char g_SoundChannelStarted[];

extern "C" int Sound_IsChannelStarted(void *o, int i)
{
    if (g_SoundChannelStarted[i])
        return 1;
    return 0;
}
