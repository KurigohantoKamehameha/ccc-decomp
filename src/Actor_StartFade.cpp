struct S1 { char pad0[0xE8]; int fE8; int fEC; int fF0; int fF4; int fF8; int fFC; };
extern "C" void Actor_StartFade(S1 *p0, int p1, int p2, int p3)
{
    p0->fE8 = p1;
    p0->fEC = p0->fF4;
    p0->fF0 = p2;
    p0->fFC = p3;
    p0->fF8 = 0;
}
