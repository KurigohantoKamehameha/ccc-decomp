#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldObj_PopDrawFlags(void)
{
    int *var_a1;
    int var_a2;
    void *temp_a3;
    void *temp_a3_2;
    void *var_a0;

    var_a2 = 0;
    var_a1 = &g_FieldObjLists;
    do {
        temp_a3 = *var_a1 + 0x230;
        var_a0 = (*(void **)((char *)temp_a3 + 4));
        if (var_a0 != temp_a3) {
            do {
                temp_a3_2 = (*(void **)((char *)var_a0 + 0));
                (*(int *)((char *)temp_a3_2 + 0xF0)) = (int)(*(int *)((char *)temp_a3_2 + 0x1D8));
                var_a0 = (*(void **)((char *)var_a0 + 4));
            } while (var_a0 != (*var_a1 + 0x230));
        }
        var_a2 += 1;
        var_a1 += 1;
    } while (var_a2 < 4);
}

#ifdef __cplusplus
}
#endif
