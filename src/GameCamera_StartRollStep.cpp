#include "game/game_camera.h"

extern "C" void GameCamera_StartRollStep(GameCamera *camera, int rollFrames, float x0)
{
    camera->rollStep = x0;
    camera->rollFrames = rollFrames;
    camera->flags = (camera->flags | 0x20);
}
