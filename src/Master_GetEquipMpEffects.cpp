#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Chara_GetKind();

void Master_GetEquipMpEffects(void *arg0, s32 *arg1, s32 *arg2)
{
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a1;
    s16 temp_s2_2;
    void *temp_s2;

    *arg1 = 0;
    *arg2 = 0;
    if (Chara_GetKind() == 0) {
        temp_s2 = M2C_FIELD(arg0, void **, 0x1B8C);
        temp_a0 = M2C_FIELD(temp_s2, s16 *, 0xA);
        if (temp_a0 != -1) {
            temp_a1 = M2C_FIELD(temp_s2, s16 *, 0xC);
            if (temp_a1 != -1) {
                *arg1 = M2C_FIELD(Equip_Find(temp_a0, temp_a1), s32 *, 0x48);
            }
        }
        temp_a0_2 = M2C_FIELD(temp_s2, s16 *, 0xE);
        if (temp_a0_2 != -1) {
            temp_s2_2 = M2C_FIELD(temp_s2, s16 *, 0x10);
            if (temp_s2_2 != -1) {
                *arg2 = M2C_FIELD(Equip_Find(temp_a0_2, temp_s2_2), s32 *, 0x48);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
