#include "game/game_camera.h"

#ifdef __cplusplus
extern "C" {
#endif
int GameCamera_SetFov(float, void *);
float GameCamera_GetFov(void *);

void GameCamera_StepFov(GameCamera *camera)
{
    int temp_a0;

    temp_a0 = camera->fovFrames;
    if (temp_a0 > 0) {
        camera->fovFrames = (int) (temp_a0 - 1);
        GameCamera_SetFov(GameCamera_GetFov(camera) + (camera->fovStep * 0.017453292f), camera);
    }
}

#ifdef __cplusplus
}
#endif
