typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Se_Play(M2C_UNK, M2C_UNK *);
extern M2C_UNK D_08B64380;

s32 func_088BB478(s32 arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(&D_08B64380, s32 *, 0x24) == 0;
    if ((temp_s0 != 0) && (arg0 & 0xFF)) {
        Se_Play(2, &D_08B64380);
    }
    return temp_s0;
}

#ifdef __cplusplus
}
#endif
