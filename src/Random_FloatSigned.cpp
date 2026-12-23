typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 Random_Next();

f32 Random_FloatSigned(void) {
    f32 var_f12;
    s32 temp_v0;

    temp_v0 = Random_Next();
    var_f12 = (f32) temp_v0;
    if (temp_v0 < 0) {
        var_f12 += 4294967296.0f;
    }
    return (var_f12 * 4.656613e-10f) - 1.0f;
}

#ifdef __cplusplus
}
#endif
