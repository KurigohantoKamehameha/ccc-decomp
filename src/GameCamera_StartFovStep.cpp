#include "game/game_camera.h"

extern "C" void GameCamera_StartFovStep(GameCamera *camera, int fovFrames, float x0)
{
    camera->fovStep = x0;
    camera->fovFrames = fovFrames;
    camera->flags = (camera->flags | 0x20);
}
