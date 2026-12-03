typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 func_08866618(M2C_UNK, M2C_UNK);
extern M2C_UNK g_GameState;

void func_0886B664(M2C_UNK arg_pad, s32 arg1, s32 arg2, M2C_UNK arg3, f32 arg0) {
    if (func_08866618(arg_pad, arg3) != 0) {
        M2C_FIELD(&g_GameState, s32 *, 0x44) = arg1;
        M2C_FIELD(&g_GameState, s32 *, 0x4C) = arg2;
        M2C_FIELD(&g_GameState, s32 *, 0x48) = (s32) arg0;
    }
}

#ifdef __cplusplus
}
#endif
