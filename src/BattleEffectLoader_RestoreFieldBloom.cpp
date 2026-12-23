typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FieldMap_RestoreBloom(s32, s32, s32);

void BattleEffectLoader_RestoreFieldBloom(s32 arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;

    temp_a2 = arg1 < 3;
    if (arg1 >= 0) {
        temp_a1 = arg1 * 4;
        if (temp_a2 != 0) {
            temp_a0 = M2C_FIELD((arg0 + temp_a1), s32 *, 0x390);
            if (temp_a0 != 0) {
                FieldMap_RestoreBloom(temp_a0, temp_a1, temp_a2);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
