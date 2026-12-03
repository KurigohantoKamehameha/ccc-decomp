typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Flag_Set(s32, M2C_UNK);
s32 func_0896AF14(s32);
extern M2C_UNK g_GameState;

void func_08805E58(s32 arg0, M2C_UNK arg1) {
    s32 var_s1;

    if (M2C_FIELD(&g_GameState, s32 *, 0x1C) != 0x6E) {
        var_s1 = (func_0896AF14(M2C_FIELD(&g_GameState, s32 *, 0x1C)) * 0xA) + arg0 + 0x12D6;
    } else {
        var_s1 = arg0 + 0x13EA;
    }
    Flag_Set(var_s1, arg1);
}

#ifdef __cplusplus
}
#endif
