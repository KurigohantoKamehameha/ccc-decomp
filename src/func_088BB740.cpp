typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK D_08B64380;

s32 func_088BB740(void) {
    s32 var_a1;

    var_a1 = 0;
    if ((M2C_FIELD(&D_08B64380, s32 *, 0x3C) == 0) || (M2C_FIELD(&D_08B64380, s32 *, 0x3C) == 1)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
