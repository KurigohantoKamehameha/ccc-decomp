extern "C" void MovieSync_GetFlags(void *, int *);

extern "C" int Movie_CheckReadDone(void *a)
{
    int st;
    MovieSync_GetFlags(a, &st);
    if (st & 0x20)
        return 1;
    return -1;
}
