#include "game/sg.h"
#include "game/libc_funcs.h"
#include "game/sg_line_funcs.h"

void *SgLine_Ctor(void *p, int b, int c, int d)
{
    SgLine_Clear((SgLine *)p);
    return p;
}

void SgLine_Clear(SgLine *line)
{
    line->flag = -1;
    memset(&line->flag + 1, 0, 0x3C);
}
