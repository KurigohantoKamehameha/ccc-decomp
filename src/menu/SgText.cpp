#include "game/libc_funcs.h"
#include "game/sg_text_funcs.h"

void *SgText_Ctor(void *p, int b, int c, int d)
{
    SgText_Clear((int)p, b, c, d);
    return p;
}

void SgText_Clear(int p0, int unused, int unused2, int unused3)
{
    memset((void *)p0, 0, 0x30);
    memset((void *)(p0 + 48), 0, 0x7D0);
}
