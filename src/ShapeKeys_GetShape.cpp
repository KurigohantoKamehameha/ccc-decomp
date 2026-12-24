extern "C" unsigned short ShapeKeys_GetShape(char *p)
{
    p -= 4;
    return *(unsigned short *)p;
}
