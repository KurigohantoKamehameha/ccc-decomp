typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_0889E4AC(s32, s32);

s32 func_0889E44C(s32 arg0) {
    s32 var_s1;
    s32 var_s2;

    var_s2 = 0;
    var_s1 = 0;
    do {
        if (func_0889E4AC(arg0, var_s1) != 0) {
            var_s2 += 1;
        }
        var_s1 += 1;
    } while (var_s1 < 9);
    return var_s2;
}

#ifdef __cplusplus
}
#endif
