#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldObj_PushDrawFlags(int arg0)
{
    int *var_a2;
    unsigned int temp_t1;
    int var_a3;
    void *temp_t0;
    void *temp_t0_2;
    void *var_a1;

    var_a3 = 0;
    var_a2 = &g_FieldObjLists;
    do {
        temp_t0 = *var_a2 + 0x230;
        var_a1 = (*(void **)((char *)temp_t0 + 4));
        if (var_a1 != temp_t0) {
            do {
                temp_t0_2 = (*(void **)((char *)var_a1 + 0));
                temp_t1 = (*(int *)((char *)temp_t0_2 + 0xF0));
                (*(int *)((char *)temp_t0_2 + 0x1D8)) = temp_t1;
                (*(int *)((char *)temp_t0_2 + 0xF0)) = (int)(temp_t1 | (unsigned int)arg0);
                var_a1 = (*(void **)((char *)var_a1 + 4));
            } while (var_a1 != (*var_a2 + 0x230));
        }
        var_a3 += 1;
        var_a2 += 1;
    } while (var_a3 < 4);
}

#ifdef __cplusplus
}
#endif
