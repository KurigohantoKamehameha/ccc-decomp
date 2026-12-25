#include "game/libc_funcs.h"
#include "game/sg_line_funcs.h"

void *SgLine_Ctor(void *p, int b, int c, int d)
{
    SgLine_Clear(p);
    return p;
}

struct S1 {
    int f0;
};

void SgLine_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = -1;
    memset(((char *)p0 + 4), 0, 0x3C);
}
