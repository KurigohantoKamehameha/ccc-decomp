extern "C" unsigned short RotationKeys_HasRandomScale(char *p)
{
    p -= 14;
    return *(unsigned short *)p;
}
