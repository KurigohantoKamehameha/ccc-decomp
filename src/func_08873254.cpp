typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_0887344C(s32, s32, M2C_UNK);
s32 Mem_New(M2C_UNK, s32, M2C_UNK);
extern M2C_UNK g_GameState;
extern s32 D_08B64F78;

s32 func_08873254(s32 arg0, M2C_UNK arg1) {
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s3;

    if (D_08B64F78 == 0) {
        temp_a1 = M2C_FIELD(&g_GameState, s32 *, 4) | 0x100000;
        M2C_FIELD(&g_GameState, s32 *, 4) = temp_a1;
        var_s3 = 0;
        temp_v0 = Mem_New(0xD0, temp_a1, 0x100000);
        if (temp_v0 != 0) {
            func_0887344C(temp_v0, arg0, arg1);
            var_s3 = temp_v0;
        }
        D_08B64F78 = var_s3;
    }
    return D_08B64F78 != 0;
}

#ifdef __cplusplus
}
#endif
