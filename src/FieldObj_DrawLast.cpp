#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/game_flags.h"

#ifdef __cplusplus
extern "C" {
#endif
void FieldObj_Draw(void *);
extern int g_FieldObjLists;

void FieldObj_DrawLast(void)
{
    int *var_s2;
    int temp_a0_2;
    int var_s3;
    void *temp_a0;
    void *temp_a1;
    void *var_s1;

    if ((Field_HasFlag(0x1100) == 0) && (g_GameState.flags & GAME_FIELD_ACTIVE)) {
        var_s3 = 0;
        var_s2 = &g_FieldObjLists;
        do {
            temp_a0 = *var_s2 + 0x230;
            var_s1 = (*(void **)((char *)temp_a0 + 4));
            if (var_s1 != temp_a0) {
                do {
                    temp_a1 = (*(void **)((char *)var_s1 + 0));
                    if (!((*(int *)((char *)temp_a1 + 0xEC)) & 0x10000)) {
                        temp_a0_2 = (*(int *)((char *)temp_a1 + 0xF0));
                        if (!(temp_a0_2 & 1) && (temp_a0_2 & 8)) {
                            FieldObj_Draw(temp_a1);
                        }
                    }
                    var_s1 = (*(void **)((char *)var_s1 + 4));
                } while (var_s1 != (*var_s2 + 0x230));
            }
            var_s3 += 1;
            var_s2 += 1;
        } while (var_s3 < 4);
    }
}

#ifdef __cplusplus
}
#endif
