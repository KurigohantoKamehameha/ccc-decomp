#define umul_ppmm(w1, w0, u, v) \
    __asm__ ("multu %2,%3" : "=l" (w0), "=h" (w1) : "d" (u), "d" (v))

#include "libgcc/udivmoddi4.h"

DItype __divdi3(DItype u, DItype v)
{
    SItype c = 0;
    DWunion uu, vv;
    DItype w;

    uu.ll = u;
    vv.ll = v;
    if (uu.s.high < 0)
        c = ~c, uu.ll = -uu.ll;
    if (vv.s.high < 0)
        c = ~c, vv.ll = -vv.ll;
    w = __udivmoddi4(uu.ll, vv.ll, (UDItype *) 0);
    if (c)
        w = -w;
    return w;
}
