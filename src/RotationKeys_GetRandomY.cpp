extern "C" float RotationKeys_GetRandomY(char *p)
{
    p -= 8;
    return *(float *)p;
}
