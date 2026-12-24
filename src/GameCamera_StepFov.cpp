#include "game/game_camera.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK GameCamera_SetFov(f32, void *);
f32 GameCamera_GetFov(void *);

void GameCamera_StepFov(GameCamera *camera)
{
    s32 temp_a0;

    temp_a0 = camera->fovFrames;
    if (temp_a0 > 0) {
        camera->fovFrames = (s32) (temp_a0 - 1);
        GameCamera_SetFov(GameCamera_GetFov(camera) + (camera->fovStep * 0.017453292f), camera);
    }
}

#ifdef __cplusplus
}
#endif
