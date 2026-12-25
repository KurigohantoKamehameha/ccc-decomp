#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void GameCamera_StepRoll(GameCamera *camera)
{
    int frames;

    frames = camera->rollFrames;
    if (frames > 0) {
        camera->rollFrames = (int)(frames - 1);
        GameCamera_SetRoll(camera, GameCamera_GetRoll(camera) + camera->rollStep);
    }
}

#ifdef __cplusplus
}
#endif
