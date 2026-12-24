#include "game/game_camera.h"

extern "C" void GameCamera_StartRollStep(GameCamera *camera, int rollFrames, float rollStep)
{
    camera->rollStep = rollStep;
    camera->rollFrames = rollFrames;
    camera->flags = (camera->flags | 0x20);
}
