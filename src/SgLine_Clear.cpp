struct S1 {
    int f0;
};

extern "C" int memset(void *, int, int);

extern "C" int SgLine_Clear(S1 *p0)
{
    p0->f0 = -1;
    int result = memset(((char *)p0 + 4), 0, 0x3C);
    return result;
}
