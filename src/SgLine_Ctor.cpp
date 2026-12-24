#include "game/sg_line_funcs.h"

void *SgLine_Ctor(void *p, int b, int c, int d)
{
    SgLine_Clear(p);
    return p;
}
