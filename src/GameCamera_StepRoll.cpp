#include "game/game_camera.h"

#ifdef __cplusplus
extern "C" {
#endif
int GameCamera_SetRoll(float, void *);
float GameCamera_GetRoll(void *);

void GameCamera_StepRoll(GameCamera *camera)
{
    int temp_a0;

    temp_a0 = camera->rollFrames;
    if (temp_a0 > 0) {
        camera->rollFrames = (int) (temp_a0 - 1);
        GameCamera_SetRoll(GameCamera_GetRoll(camera) + camera->rollStep, camera);
    }
}

#ifdef __cplusplus
}
#endif
