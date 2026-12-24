extern "C" int ShapeKeys_GetRotationOrder(char *p)
{
    p -= 8;
    return *(int *)p;
}
