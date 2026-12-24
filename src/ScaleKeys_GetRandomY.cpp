extern "C" float ScaleKeys_GetRandomY(char *p)
{
    return *(float *)(p - 8);
}
