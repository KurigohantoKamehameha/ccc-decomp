typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
f32 func_0882C598(s32);
extern s32 D_08A27468;

f32 EffectCamera_GetFov(void) {
    if (D_08A27468 != 0) {
        return func_0882C598(D_08A27468);
    }
    return 0.0f;
}

#ifdef __cplusplus
}
#endif
