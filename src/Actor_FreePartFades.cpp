struct S1 { char pad0[0x904]; int partFades; int partFadeCount; };
extern "C" int __vec_delete(int, int, int, int, int, int);
extern "C" void Actor_FreePartFades(S1 *p0)
{
    if (!(p0->partFades == 0)) {
        __vec_delete(p0->partFades, -1, 0x1C, 0, 1, 0);
        p0->partFades = 0;
    }
    p0->partFadeCount = 0;
}
