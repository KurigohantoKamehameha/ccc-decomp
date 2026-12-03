typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_08946A84();

f32 func_08946CBC(void) {
    f32 var_f12;
    s32 temp_v0;

    temp_v0 = func_08946A84();
    var_f12 = (f32) temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return (var_f12 * 2.3283064e-10f) - 0.5f;
}

#ifdef __cplusplus
}
#endif
