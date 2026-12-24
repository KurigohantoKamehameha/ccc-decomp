#include "game/sg_text_funcs.h"

void *SgText_Ctor(void *p, int b, int c, int d)
{
    SgText_Clear((int)p, b, c, d);
    return p;
}
