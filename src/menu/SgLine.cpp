#include "game/sg.h"
#include "game/libc_funcs.h"
#include "game/sg_line_funcs.h"

void *SgLine_Ctor(void *line, int unused0, int unused1, int unused2)
{
    SgLine_Clear((SgLine *)line);
    return line;
}

void SgLine_Clear(SgLine *line)
{
    line->flag = -1;
    memset(&line->flag + 1, 0, 0x3C);
}
