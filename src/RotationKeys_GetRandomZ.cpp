extern "C" float RotationKeys_GetRandomZ(char *p)
{
    p -= 4;
    return *(float *)p;
}
