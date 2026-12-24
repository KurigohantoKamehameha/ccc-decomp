#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_089BDB14;
extern int D_089BDB1C;

int FieldObj_IsTreasure(int arg0)
{
    int temp_s0;

    if ((arg0 != 0) &&
        ((temp_s0 = arg0 + 0x120, (strcmp((const char *)temp_s0, (const char *)&D_089BDB14) == 0)) || (strcmp((const char *)temp_s0, (const char *)&D_089BDB1C) == 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
