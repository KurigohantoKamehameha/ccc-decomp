extern "C" unsigned char g_At3Playing[];
extern "C" int At3_IsValidChannel(int);

extern "C" int At3_IsPlaying(int i)
{
    if (!At3_IsValidChannel(i))
        return 0;
    return g_At3Playing[i] != 0;
}
