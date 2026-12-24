#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_089BDAC4;
extern int D_089BDAD0;
extern int D_08A2965C;
extern int D_08A29660;
extern int D_08A29664;

int FieldObj_IsWall(int arg0)
{
    int temp_s0;
    int temp_s1;
    int temp_s1_2;
    int temp_s1_3;

    if ((arg0 != 0) &&
        ((temp_s1 = D_08A2965C, temp_s0 = arg0 + 0x120, (strncmp((const char *)temp_s0, (const char *)temp_s1, strlen((const char *)temp_s1)) == 0)) ||
            (temp_s1_2 = D_08A29660, (strncmp((const char *)temp_s0, (const char *)temp_s1_2, strlen((const char *)temp_s1_2)) == 0)) ||
            (temp_s1_3 = D_08A29664, (strncmp((const char *)temp_s0, (const char *)temp_s1_3, strlen((const char *)temp_s1_3)) == 0)) ||
            (strcmp((const char *)temp_s0, (const char *)&D_089BDAC4) == 0) || (strcmp((const char *)temp_s0, (const char *)&D_089BDAD0) == 0))) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
