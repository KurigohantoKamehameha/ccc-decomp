extern "C" unsigned short PositionKeys_GetAttachKind(char *p)
{
    return *(unsigned short *)(p - 2);
}
