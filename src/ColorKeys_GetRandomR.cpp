extern "C" float ColorKeys_GetRandomR(char *p)
{
    return *(float *)(p - 16);
}
