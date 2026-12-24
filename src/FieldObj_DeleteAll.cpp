#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
void FieldObj_Delete(void *);

void FieldObj_DeleteAll(void)
{
    int *var_s0;
    int var_s1;
    void *temp_a1;
    void *temp_s2;
    void *var_a0;

    var_s1 = 0;
    var_s0 = &g_FieldObjLists;
    do {
        temp_a1 = *var_s0 + 0x230;
        var_a0 = (*(void **)((char *)temp_a1 + 4));
        if (var_a0 != temp_a1) {
            do {
                temp_s2 = (*(void **)((char *)var_a0 + 4));
                FieldObj_Delete((*(void **)((char *)var_a0 + 0)));
                var_a0 = temp_s2;
            } while (var_a0 != (*var_s0 + 0x230));
        }
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 4);
}

#ifdef __cplusplus
}
#endif
