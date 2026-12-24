extern "C" float ScaleKeys_GetScale(char *p)
{
    return *(float *)(p - 16);
}
