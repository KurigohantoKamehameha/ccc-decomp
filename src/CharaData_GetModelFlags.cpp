typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_0896B21C(s32, s32);

s32 CharaData_GetModelFlags(s32 *arg0)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 var_s1;
    s32 var_s1_2;

    temp_a0 = *arg0;
    var_s1_2 = 0;
    if (temp_a0 & 1) {
        var_s1_2 = 1;
    }
    if (temp_a0 & 4) {
        var_s1_2 |= 8;
    }
    if (temp_a0 & 0x10) {
        var_s1_2 |= 0x10;
    }
    if (temp_a0 & 0x20) {
        var_s1_2 |= 0x20;
    }
    temp_a1 = temp_a0 & 0x200;
    if (temp_a1 != 0) {
        var_s1_2 |= 0x400;
    }
    temp_a0_2 = temp_a0 & 0x400;
    if (temp_a0_2 != 0) {
        var_s1_2 |= 0x800;
    }
    var_s1 = var_s1_2 | 0x200;
    if ((func_0896B21C(temp_a0_2, temp_a1) != 0) && (*arg0 & 0x80)) {
        var_s1 |= 0x100;
    }
    return var_s1;
}

#ifdef __cplusplus
}
#endif
