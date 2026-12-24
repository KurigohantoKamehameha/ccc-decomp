#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_089BDB7C;

int FieldObj_IsEnemyFlag(int arg0)
{
    if (FieldObj_IsEnemyFlagObj((FieldObj *)arg0) == 0) {
        return -1;
    }
    return atoi((const char *)(arg0 + strlen((const char *)&D_089BDB7C) + 0x140));
}

#ifdef __cplusplus
}
#endif
