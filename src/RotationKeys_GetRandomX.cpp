extern "C" float RotationKeys_GetRandomX(char *p)
{
    p -= 12;
    return *(float *)p;
}
