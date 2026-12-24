#include "game/field_obj_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
void FieldObj_Delete(void *);

void FieldObj_DeleteByFlags(int arg0)
{
    int *var_s2;
    int var_s3;
    void *temp_a0;
    void *temp_a0_2;
    void *var_s1;

    var_s3 = 0;
    var_s2 = &g_FieldObjLists;
    do {
        temp_a0 = *var_s2 + 0x230;
        var_s1 = (*(void **)((char *)temp_a0 + 4));
        if (var_s1 != temp_a0) {
            do {
                temp_a0_2 = (*(void **)((char *)var_s1 + 0));
                var_s1 = (*(void **)((char *)var_s1 + 4));
                if ((*(int *)((char *)temp_a0_2 + 0xEC)) & arg0) {
                    FieldObj_Delete(temp_a0_2);
                }
            } while (var_s1 != (*var_s2 + 0x230));
        }
        var_s3 += 1;
        var_s2 += 1;
    } while (var_s3 < 4);
}

#ifdef __cplusplus
}
#endif
