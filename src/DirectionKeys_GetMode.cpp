extern "C" int DirectionKeys_GetMode(char *p)
{
    p -= 8;
    return *(int *)p;
}
