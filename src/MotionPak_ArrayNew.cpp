#include "game/heap_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/field_model_globals.h"

int MotionPak_ArrayNew(int p0)
{
    int r0 = (int)Heap_Get(0x3);
    int r1 = (int)Heap_NewOrFail((void *)r0, p0, 0x24, 0x10, (const char *)(&D_089BDAE0), 0x9D);
    return r1;
}
