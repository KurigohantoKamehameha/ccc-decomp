extern "C" unsigned short OffsetKeys_IsScaled(char *p)
{
    return *(unsigned short *)(p - 2);
}
