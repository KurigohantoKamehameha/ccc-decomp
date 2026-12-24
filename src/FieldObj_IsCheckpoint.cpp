#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

int FieldObj_IsCheckpoint(int p0)
{
    if (p0 == 0) {
        return 0;
    }
    int r0 = strcmp((const char *)(p0 + 288), (const char *)(&D_089BDA78));
    if (r0 != 0) {
        return 0;
    }
    return 0x1;
}
