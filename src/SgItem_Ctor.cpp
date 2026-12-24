struct S1 {
    char pad0[0x30];
    int f30;
};

extern "C" int memset(S1 *, int, int);

extern "C" void *SgItem_Ctor(S1 *p0)
{
    p0->f30 = -1;
    memset(p0, 0, 0x30);
    memset((S1 *)((char *)p0 + 52), 0, 0x2C);
    return p0;
}
