typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Flag_Set(s32, M2C_UNK);
s32 func_0896ACBC(s32);
extern M2C_UNK g_GameState;

void func_08805F60(s32 arg0, M2C_UNK arg1) {
    Flag_Set((func_0896ACBC(M2C_FIELD(&g_GameState, s32 *, 0x1C)) * 0xA) + arg0 + 0x1019, arg1);
}

#ifdef __cplusplus
}
#endif
