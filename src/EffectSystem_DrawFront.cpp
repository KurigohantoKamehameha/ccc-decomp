typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK EffectLists_DrawFront(M2C_UNK);
M2C_UNK EffectRender_Begin();
M2C_UNK EffectRender_End();
extern s32 g_EffectSystem;

void EffectSystem_DrawFront(void) {
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawFront(1);
    } else {
        EffectLists_DrawFront(0);
    }
    EffectRender_End();
}

#ifdef __cplusplus
}
#endif
