#define umul_ppmm(w1, w0, u, v) \
    __asm__ ("multu %2,%3" : "=l" (w0), "=h" (w1) : "d" (u), "d" (v))

#include "libgcc/udivmoddi4.h"

UDItype __umoddi3(UDItype u, UDItype v)
{
    UDItype w;

    (void) __udivmoddi4(u, v, &w);
    return w;
}
