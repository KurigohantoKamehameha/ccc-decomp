extern "C" unsigned short ShapeKeys_IsAttachRotated(char *p)
{
    p -= 2;
    return *(unsigned short *)p;
}
