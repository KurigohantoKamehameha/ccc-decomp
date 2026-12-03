typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int Flag_Get(int);
s32 func_0896ACBC(s32);
extern M2C_UNK g_GameState;

s32 func_08805DB4(s32 arg0) {
    s32 temp_a0;

    temp_a0 = func_0896ACBC(M2C_FIELD(&g_GameState, s32 *, 0x1C));
    if (arg0 != -1) {
        return Flag_Get((temp_a0 << 5) + arg0 + 0xA79);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
