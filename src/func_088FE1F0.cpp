typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 func_088FCBC0(void *, M2C_UNK);
s32 func_088FCFF4(void *, s32);
M2C_UNK func_088FE274(void *, M2C_UNK, M2C_UNK, M2C_UNK);

void func_088FE1F0(void *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        temp_v0 = func_088FCBC0(arg0, arg1);
        if ((temp_v0 != 0) && (func_088FCFF4(arg0, temp_v0) >= 0)) {
            func_088FE274(arg0, arg1, arg2, arg3);
        }
    }
}

#ifdef __cplusplus
}
#endif
