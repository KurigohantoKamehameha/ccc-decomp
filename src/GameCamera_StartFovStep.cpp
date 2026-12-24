#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

void GameCamera_StartFovStep(GameCamera *camera, int fovFrames, float fovStep)
{
    camera->fovStep = fovStep;
    camera->fovFrames = fovFrames;
    camera->flags = (camera->flags | 0x20);
}
