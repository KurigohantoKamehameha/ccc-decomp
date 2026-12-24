extern "C" int At3_IsPlaying(int);

extern "C" int Sound_IsStreamPlaying(void *o, int x)
{
    if (At3_IsPlaying(x))
        return 1;
    return 0;
}
