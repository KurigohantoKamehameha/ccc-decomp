#include "game/libc_funcs.h"
#include "game/sg_item_funcs.h"

struct S1 {
    char pad0[0x30];
    int f30;
};

void *SgItem_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f30 = -1;
    memset(p0, 0, 0x30);
    memset((S1 *)((char *)p0 + 52), 0, 0x2C);
    return p0;
}
