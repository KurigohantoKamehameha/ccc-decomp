extern "C" int MovieSync_GetFlags(int, void *);

extern "C" int Movie_CheckEndFlag(int p0)
{
    int l0;
    MovieSync_GetFlags(p0, (&l0));
    if ((l0 & 0x800) == 0) {
        return 0;
    }
    return -1;
}
