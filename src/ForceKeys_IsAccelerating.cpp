extern "C" unsigned short ForceKeys_IsAccelerating(char *p)
{
    p -= 8;
    return *(unsigned short *)p;
}
