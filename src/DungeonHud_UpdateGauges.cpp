#include "game/dungeon_hud_funcs.h"
#include "game/save.h"

extern "C" {

void DungeonHud_UpdateGauges(DungeonHud *dungeonHud)
{
    float var_f13;
    float var_f13_2;
    float var_f13_3;
    void *temp_a1;
    void *temp_a3;
    temp_a1 = *((void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) + 4));
    temp_a3 = *((void **)(((signed char *)temp_a1) + 0x50));
    if ((*((int *)(((signed char *)(&g_Save)) + 0xEF8))) <= 0) {
        var_f13 = 0.0f;
    } else {
        var_f13 = ((float)(*((int *)(((signed char *)(&g_Save)) + 0xF00)))) /
                  ((float)(*((int *)(((signed char *)(&g_Save)) + 0xEF8))));
    }
    *((float *)(((signed char *)(*(
                    (void **)(((signed char *)(*(
                                  (void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) + 4)))) +
                              0x88)))) +
                0xF94)) = (float)(var_f13 * 100.0f);
    *((float *)(((signed char *)temp_a3) + 0x1AC)) =
        (float)((*((float *)(((signed char *)temp_a3) + 0x1AC))) * var_f13);
    if ((*((int *)(((signed char *)(&g_Save)) + 0xEFC))) != 0) {
        if ((*((int *)(((signed char *)(&g_Save)) + 0xEFC))) <= 0) {
            var_f13_2 = 0.0f;
        } else {
            var_f13_2 = ((float)(*((int *)(((signed char *)(&g_Save)) + 0xF04)))) /
                        ((float)(*((int *)(((signed char *)(&g_Save)) + 0xEFC))));
        }
        *((float *)(((signed char *)(*(
                        (void **)(((signed char *)(*(
                                      (void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) + 4)))) +
                                  0x88)))) +
                    0x1174)) = (float)(var_f13_2 * 100.0f);
        *((float *)(((signed char *)temp_a3) + 0x1E0)) =
            (float)((*((float *)(((signed char *)temp_a3) + 0x1E0))) * var_f13_2);
    }
    if ((*((short *)(((signed char *)(&g_Save)) + 0xCD6))) != 0) {
        if ((*((short *)(((signed char *)(&g_Save)) + 0xCD6))) <= 0) {
            var_f13_3 = 0.0f;
        } else {
            var_f13_3 = ((float)(*((short *)(((signed char *)(&g_Save)) + 0xCD8)))) /
                        ((float)(*((short *)(((signed char *)(&g_Save)) + 0xCD6))));
        }
        *((float *)(((signed char *)(*(
                        (void **)(((signed char *)(*(
                                      (void **)(((signed char *)(*((void **)(((signed char *)dungeonHud) + 0x48)))) + 4)))) +
                                  0x88)))) +
                    0x1354)) = (float)(var_f13_3 * 100.0f);
        *((float *)(((signed char *)temp_a3) + 0x214)) =
            (float)((*((float *)(((signed char *)temp_a3) + 0x214))) * var_f13_3);
    }
}
}
