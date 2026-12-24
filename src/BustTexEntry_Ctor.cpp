struct S1 {
    int f0;
    int id;
    int f8;
};

extern "C" void BustTexEntry_Ctor(S1 *p0)
{
    p0->f0 = -1;
    p0->id = -1;
    p0->f8 = 0;
}
