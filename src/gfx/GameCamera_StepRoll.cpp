#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void GameCamera_StepRoll(GameCamera *camera)
{
    int temp_a0;

    temp_a0 = camera->rollFrames;
    if (temp_a0 > 0) {
        camera->rollFrames = (int)(temp_a0 - 1);
        GameCamera_SetRoll(camera, GameCamera_GetRoll(camera) + camera->rollStep);
    }
}

#ifdef __cplusplus
}
#endif
