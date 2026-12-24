#include "game/field_obj_globals.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
void FieldObj_Delete(void *);
void FieldObj_UpdateMove(void *);
int FieldObj_Update(void *);

void FieldObj_UpdateAll(void)
{
    int *var_s5;
    int temp_a0_2;
    int var_s6;
    void *temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s6 = 0;
    var_s5 = &g_FieldObjLists;
    do {
        temp_a0 = *var_s5 + 0x230;
        var_s4 = (*(void **)((char *)temp_a0 + 4));
        if (var_s4 != temp_a0) {
            do {
                temp_s3 = (*(void **)((char *)var_s4 + 0));
                temp_a0_2 = (*(int *)((char *)temp_s3 + 0xEC));
                var_s4 = (*(void **)((char *)var_s4 + 4));
                if (!(temp_a0_2 & 0x8000) && (!(temp_a0_2 & 0x100000) || ((*(int *)&g_GameState) == 0)) &&
                    !(temp_a0_2 & 0x10000)) {
                    FieldObj_UpdateMove(temp_s3);
                    if (FieldObj_Update(temp_s3) == 0) {
                        FieldObj_Delete(temp_s3);
                    }
                }
            } while (var_s4 != (*var_s5 + 0x230));
        }
        var_s6 += 1;
        var_s5 += 1;
    } while (var_s6 < 4);
}

#ifdef __cplusplus
}
#endif
