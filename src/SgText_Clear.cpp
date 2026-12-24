#include "game/libc_funcs.h"
#include "game/sg_text_funcs.h"

void SgText_Clear(int p0, int arg1, int arg2, int arg3)
{
    memset((void *)p0, 0, 0x30);
    memset((void *)(p0 + 48), 0, 0x7D0);
}
