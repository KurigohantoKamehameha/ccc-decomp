#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
void *InfoMatrixGroups_Ctor(void *arg0)
{
    float new_var;
    *((int *)(((signed char *)arg0) + 0x8C)) = 0;
    *((int *)(((signed char *)arg0) + 0x210)) = 0;
    *((float *)(((signed char *)arg0) + 0x214)) = 0.0f;
    *((float *)(((signed char *)arg0) + 0x218)) = 0.0f;
    InfoMatrixRules_Ctor((void *)(((signed char *)arg0) + 0x224));
    memset(arg0, -1, 0x18);
    memset((void *)(((signed char *)arg0) + 0x18), -1, 0x18);
    memset((void *)(((signed char *)arg0) + 0x30), -1, 0x18);
    memset((void *)(((signed char *)arg0) - -0x4C), -1, 0x40);
    memset((void *)(((signed char *)arg0) + 0x90), -1, 0x180);
    new_var = 12.75f;
    *((int *)(((signed char *)arg0) + 0x48)) = -1;
    *((float *)(((signed char *)arg0) + 0x214)) = 255.0f;
    *((float *)(((signed char *)arg0) + 0x218)) = (float)(-new_var);
    return arg0;
}
}
