extern "C" void SgText_Clear(void *, int, int, int);

extern "C" void *SgText_Ctor(void *p, int b, int c, int d)
{
    SgText_Clear(p, b, c, d);
    return p;
}
