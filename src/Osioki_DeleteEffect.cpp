struct S1 { char pad0[0x92C]; int f92C; };
extern "C" int Effect_RequestEnd(int);
extern "C" void Osioki_DeleteEffect(S1 *p0)
{
    if (p0->f92C == 0) {
        return;
    }
    Effect_RequestEnd(p0->f92C);
    p0->f92C = 0;
}
