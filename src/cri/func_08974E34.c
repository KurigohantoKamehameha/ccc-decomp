#include "game/addr.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int func_08974488(int);
int func_089834F4(void);
int func_0898352C(void);
s32 func_08974D40(s32);
s32 func_08974D98(Addr, s32, s32);

s32 func_08974E34(void *arg0, void *arg1, s32 arg2) {
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_s3 = func_08974D40(arg2);
    temp_v0 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_v0 > 0) {
        M2C_FIELD(arg0, s32 *, 4) = (s32) (func_08974488(temp_v0) + arg2);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + (func_089834F4() * 0x1C) + 0x1C);
    }
    temp_v0_2 = M2C_FIELD(arg1, s32 *, 0);
    if (temp_v0_2 > 0) {
        M2C_FIELD(arg0, s32 *, 0) = func_08974D98(0, temp_v0_2, arg2);
    }
    temp_v0_3 = M2C_FIELD(arg1, s32 *, 8);
    if (temp_v0_3 > 0) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (func_08974488(temp_v0_3) + arg2);
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) + (func_0898352C() * 0x1C) + 0x1C);
    }
    return temp_s3;
}

#ifdef __cplusplus
}
#endif
