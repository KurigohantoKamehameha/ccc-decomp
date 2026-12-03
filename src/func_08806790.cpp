typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
extern M2C_UNK D_08AF5E18;
extern M2C_UNK D_08B5D228;
extern M2C_UNK D_4000200;

void func_08806790(void) {
    M2C_FIELD(&D_08AF5E18, s32 *, 0x68) = (s32) (M2C_FIELD(&D_08AF5E18, s32 *, 0x68) + 1);
    M2C_FIELD(&D_08B5D228, s32 *, 8) = -1;
    M2C_FIELD(&D_08B5D228, s32 *, 4) = (s32) (M2C_FIELD(&D_08B5D228, s32 *, 4) | (s32) &D_4000200);
}

#ifdef __cplusplus
}
#endif
