#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int strcmp(int, int);

void FieldObj_ClearFlagsByName(int arg0, int arg1)
{
    int *var_s4;
    int var_s5;
    void *temp_a0;
    void *temp_s2;
    void *var_s3;

    var_s5 = 0;
    var_s4 = &g_FieldObjLists;
    do {
        temp_a0 = *var_s4 + 0x230;
        var_s3 = (*(void **)((char *)temp_a0 + 4));
        if (var_s3 != temp_a0) {
            do {
                temp_s2 = (*(void **)((char *)var_s3 + 0));
                if (strcmp((int)((signed char *)temp_s2 + 0x120), arg0) == 0) {
                    (*(int *)((char *)temp_s2 + 0xEC)) = (int)((*(int *)((char *)temp_s2 + 0xEC)) & ~arg1);
                }
                var_s3 = (*(void **)((char *)var_s3 + 4));
            } while (var_s3 != (*var_s4 + 0x230));
        }
        var_s5 += 1;
        var_s4 += 1;
    } while (var_s5 < 4);
}

#ifdef __cplusplus
}
#endif
