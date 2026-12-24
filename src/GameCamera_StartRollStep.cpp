#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

void GameCamera_StartRollStep(GameCamera *camera, int rollFrames, float rollStep)
{
    camera->rollStep = rollStep;
    camera->rollFrames = rollFrames;
    camera->flags = (camera->flags | 0x20);
}
