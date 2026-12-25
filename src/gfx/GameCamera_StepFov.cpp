#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void GameCamera_StepFov(GameCamera *camera)
{
    int temp_a0;

    temp_a0 = camera->fovFrames;
    if (temp_a0 > 0) {
        camera->fovFrames = (int)(temp_a0 - 1);
        GameCamera_SetFov(camera, GameCamera_GetFov(camera) + (camera->fovStep * 0.017453292f));
    }
}

#ifdef __cplusplus
}
#endif
