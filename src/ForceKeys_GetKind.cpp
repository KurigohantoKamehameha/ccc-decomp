extern "C" unsigned short ForceKeys_GetKind(char *p)
{
    p -= 6;
    return *(unsigned short *)p;
}
