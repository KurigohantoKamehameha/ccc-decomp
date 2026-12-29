#include "game/sg.h"
#include "game/libc_funcs.h"
#include "game/sg_line_funcs.h"

void *SgLine_Ctor(void *p, int b, int c, int d)
{
    SgLine_Clear(p);
    return p;
}

void SgLine_Clear(void *p0Arg)
{
    SgLine *p0 = (SgLine *)p0Arg;
    p0->flag = -1;
    memset(((char *)p0 + 4), 0, 0x3C);
}
