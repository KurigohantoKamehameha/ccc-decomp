struct S1 {
    int f0;
};

extern "C" int memset(S1 *, int, int);

extern "C" void *InfoMatrixRules_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    memset(p0, 0, 0x5EC);
    p0->f0 = -1;
    return p0;
}
