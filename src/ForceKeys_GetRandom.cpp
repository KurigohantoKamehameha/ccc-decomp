extern "C" float ForceKeys_GetRandom(char *p)
{
    p -= 4;
    return *(float *)p;
}
