typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
void EffectSystem_SetPaused(int);
extern s32 g_GameState;

void GameState_Set(s32 arg0) {
    g_GameState = arg0;
    if (arg0 != 0) {
        EffectSystem_SetPaused(1);
        return;
    }
    EffectSystem_SetPaused(0);
}

#ifdef __cplusplus
}
#endif
