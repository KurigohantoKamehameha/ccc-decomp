#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_08A29650;
extern int D_08A29654;

int FieldObj_IsDoor(int arg0)
{
    int temp_s0;
    int temp_s1;
    int temp_s1_2;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A29650, temp_s0 = arg0 + 0x120, (strncmp((const char *)temp_s0, (const char *)temp_s1, strlen((const char *)temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29654, (strncmp((const char *)temp_s0, (const char *)temp_s1_2, strlen((const char *)temp_s1_2)) == 0)))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
