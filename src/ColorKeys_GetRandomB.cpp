extern "C" float ColorKeys_GetRandomB(char *p)
{
    return *(float *)(p - 8);
}
