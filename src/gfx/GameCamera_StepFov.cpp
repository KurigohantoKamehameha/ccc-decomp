#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void GameCamera_StepFov(GameCamera *camera)
{
    int frames;

    frames = camera->fovFrames;
    if (frames > 0) {
        camera->fovFrames = (int)(frames - 1);
        GameCamera_SetFov(camera, GameCamera_GetFov(camera) + (camera->fovStep * 0.017453292f));
    }
}

#ifdef __cplusplus
}
#endif
