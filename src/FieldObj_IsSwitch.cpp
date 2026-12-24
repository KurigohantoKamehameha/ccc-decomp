#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int FieldObj_IsSwitch(int arg0)
{
    if ((arg0 != 0) && (strncmp((const char *)(arg0 + 0x120), (const char *)&D_089BDA90, strlen((const char *)&D_089BDA90)) == 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
