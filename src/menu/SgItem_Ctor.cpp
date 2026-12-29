#include "game/sg.h"
#include "game/libc_funcs.h"
#include "game/sg_item_funcs.h"

void *SgItem_Ctor(void *p0Arg)
{
    SgItem *p0 = (SgItem *)p0Arg;
    p0->f30 = -1;
    memset(p0, 0, 0x30);
    memset((SgItem *)((char *)p0 + 52), 0, 0x2C);
    return p0;
}
