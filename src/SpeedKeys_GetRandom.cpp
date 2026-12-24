extern "C" float SpeedKeys_GetRandom(char *p)
{
    return *(float *)(p - 4);
}
