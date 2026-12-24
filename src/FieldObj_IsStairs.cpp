#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

extern "C" char D_089BDB54[];

int FieldObj_IsStairs(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((const char *)(p0 + 288), (const char *)(&D_089BDB54));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}
