typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
f32 GameCamera_GetFov(s32);
extern s32 g_Camera;

f32 EffectCamera_GetFov(void)
{
    if (g_Camera != 0) {
        return GameCamera_GetFov(g_Camera);
    }
    return 0.0f;
}

#ifdef __cplusplus
}
#endif
