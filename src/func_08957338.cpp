typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_0896BC54(M2C_UNK *);
M2C_UNK func_0896BD10();
extern M2C_UNK D_08A2D238;

M2C_UNK **func_08957338(M2C_UNK **arg0) {
    *arg0 = &D_08A2D238;
    if (func_0896BC54(&D_08A2D238) != 0) {
        func_0896BD10();
    }
    return arg0;
}

#ifdef __cplusplus
}
#endif
