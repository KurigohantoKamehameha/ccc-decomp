extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
extern M2C_UNK g_Save;

void DungeonHud_UpdateGauges(void *arg0)
{
    f32 var_f13;
    f32 var_f13_2;
    f32 var_f13_3;
    void *temp_a1;
    void *temp_a3;
    temp_a1 = *((void **)(((s8 *)(*((void **)(((s8 *)arg0) + 0x48)))) + 4));
    temp_a3 = *((void **)(((s8 *)temp_a1) + 0x50));
    if ((*((s32 *)(((s8 *)(&g_Save)) + 0xEF8))) <= 0) {
        var_f13 = 0.0f;
    } else {
        var_f13 = ((f32)(*((s32 *)(((s8 *)(&g_Save)) + 0xF00)))) / ((f32)(*((s32 *)(((s8 *)(&g_Save)) + 0xEF8))));
    }
    *((f32 *)(((s8 *)(*((void **)(((s8 *)(*((void **)(((s8 *)(*((void **)(((s8 *)arg0) + 0x48)))) + 4)))) + 0x88)))) +
              0xF94)) = (f32)(var_f13 * 100.0f);
    *((f32 *)(((s8 *)temp_a3) + 0x1AC)) = (f32)((*((f32 *)(((s8 *)temp_a3) + 0x1AC))) * var_f13);
    if ((*((s32 *)(((s8 *)(&g_Save)) + 0xEFC))) != 0) {
        if ((*((s32 *)(((s8 *)(&g_Save)) + 0xEFC))) <= 0) {
            var_f13_2 = 0.0f;
        } else {
            var_f13_2 = ((f32)(*((s32 *)(((s8 *)(&g_Save)) + 0xF04)))) / ((f32)(*((s32 *)(((s8 *)(&g_Save)) + 0xEFC))));
        }
        *((f32 *)(((s8 *)(*(
                      (void **)(((s8 *)(*((void **)(((s8 *)(*((void **)(((s8 *)arg0) + 0x48)))) + 4)))) + 0x88)))) +
                  0x1174)) = (f32)(var_f13_2 * 100.0f);
        *((f32 *)(((s8 *)temp_a3) + 0x1E0)) = (f32)((*((f32 *)(((s8 *)temp_a3) + 0x1E0))) * var_f13_2);
    }
    if ((*((s16 *)(((s8 *)(&g_Save)) + 0xCD6))) != 0) {
        if ((*((s16 *)(((s8 *)(&g_Save)) + 0xCD6))) <= 0) {
            var_f13_3 = 0.0f;
        } else {
            var_f13_3 = ((f32)(*((s16 *)(((s8 *)(&g_Save)) + 0xCD8)))) / ((f32)(*((s16 *)(((s8 *)(&g_Save)) + 0xCD6))));
        }
        *((f32 *)(((s8 *)(*(
                      (void **)(((s8 *)(*((void **)(((s8 *)(*((void **)(((s8 *)arg0) + 0x48)))) + 4)))) + 0x88)))) +
                  0x1354)) = (f32)(var_f13_3 * 100.0f);
        *((f32 *)(((s8 *)temp_a3) + 0x214)) = (f32)((*((f32 *)(((s8 *)temp_a3) + 0x214))) * var_f13_3);
    }
}
}
