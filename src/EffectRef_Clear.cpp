struct S1;

struct S1 {
    int f0;
    int f4;
    int f8;
};

extern "C" void EffectRef_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = 0;
    p0->f4 = 0;
    p0->f8 = 0;
}
