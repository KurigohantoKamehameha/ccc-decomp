extern "C" void SgLine_Clear(void *, int, int, int);

extern "C" void *SgLine_Ctor(void *p, int b, int c, int d)
{
    SgLine_Clear(p, b, c, d);
    return p;
}
