#define NULL 0
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK g_EffectSlots;

void *EffectSlots_FindByKey2(s32 arg0) {
    M2C_UNK *var_a1;
    s32 var_a2;
    void *temp_v0;

    var_a2 = 0;
    var_a1 = &g_EffectSlots;
loop_1:
    temp_v0 = M2C_FIELD(var_a1, void **, 4);
    if ((temp_v0 == NULL) || (M2C_FIELD(temp_v0, s32 *, 0x164) != arg0)) {
        var_a2 += 1;
        var_a1 += 4;
        if (var_a2 >= 0x24) {
            return NULL;
        }
        goto loop_1;
    }
    return temp_v0;
}

#ifdef __cplusplus
}
#endif
