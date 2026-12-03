typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 func_088050FC(s32, s32);
M2C_UNK func_08873E34(s32, M2C_UNK, M2C_UNK);
M2C_UNK func_08874024(s32, M2C_UNK);
M2C_UNK func_0887402C(s32, M2C_UNK);
s32 func_088E7C10(M2C_UNK);
extern M2C_UNK g_GameState;

void func_08959B4C(void *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_s1;
    s32 temp_s3;

    temp_s3 = ((void *)((s8 *)arg0 + 0x50));
    func_08874024(temp_s3, arg2);
    func_0887402C(temp_s3, arg3);
    func_08873E34(temp_s3, arg1, 0);
    temp_s1 = func_088E7C10(0);
    M2C_FIELD(arg0, s32 *, 0x168) = func_088050FC(temp_s1, func_088E7C10(1));
    M2C_FIELD(arg0, s32 *, 0x16C) = -1;
    M2C_FIELD(&g_GameState, s32 *, 4) = (s32) (M2C_FIELD(&g_GameState, s32 *, 4) | 0x100000);
}

#ifdef __cplusplus
}
#endif
