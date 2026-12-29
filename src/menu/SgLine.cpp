#include "game/sg.h"
#include "game/libc_funcs.h"
#include "game/sg_line_funcs.h"

void *SgLine_Ctor(void *p, int b, int c, int d)
{
    SgLine_Clear(p);
    return p;
}

void SgLine_Clear(void *memory)
{
    SgLine *line = (SgLine *)memory;
    line->flag = -1;
    memset(&line->flag + 1, 0, 0x3C);
}
