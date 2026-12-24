typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Model_Load(M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK Model_InitFrom(M2C_UNK, s32, M2C_UNK, s32);

s32 CharaData_GetModel(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3)
{
    s32 temp_a3;

    temp_a3 = arg3 & 0xFF;
    if (arg0 != 0) {
        Model_InitFrom(arg1, arg0 + 0x20, 8, temp_a3);
        return 1;
    }
    Model_Load(arg1, arg2, 0, temp_a3);
    return 1;
}

#ifdef __cplusplus
}
#endif
