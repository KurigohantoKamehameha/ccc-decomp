typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Flag_Set(int, int);
s32 func_0896ACBC(s32);
extern M2C_UNK g_GameState;

void func_088063FC(s32 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = (func_0896ACBC(M2C_FIELD(&g_GameState, s32 *, 0x1C)) * 0xA) + arg0 + 0x1240;
    if (M2C_FIELD(&g_GameState, s32 *, 0x1C) == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    Flag_Set(var_a0, arg1);
}

#ifdef __cplusplus
}
#endif
