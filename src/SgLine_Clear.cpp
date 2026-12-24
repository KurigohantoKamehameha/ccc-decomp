struct S1 {
    int f0;
};

extern "C" int memset(void *, int, int);

extern "C" void SgLine_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = -1;
    memset(((char *)p0 + 4), 0, 0x3C);
}
