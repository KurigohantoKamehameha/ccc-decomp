#include "game/d_list_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/fixed_pool_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_FieldObjLists;
extern int g_FieldObjPool;

int FieldObj_InitLists(void)
{
    int *var_s0;
    int temp_v0;
    int var_s1;

    g_FieldObjPool = (int)FixedPool_New(0x420, 0x80);
    var_s1 = 0;
    var_s0 = &g_FieldObjLists;
    do {
        temp_v0 = (int)FixedPool_Take((void *)g_FieldObjPool);
        *var_s0 = temp_v0;
        DList_Init((DListNode *)(temp_v0 + 0x230));
        var_s1 += 1;
        var_s0 = (int *)((signed char *)var_s0 + 4);
    } while (var_s1 < 4);
    return 1;
}

#ifdef __cplusplus
}
#endif
