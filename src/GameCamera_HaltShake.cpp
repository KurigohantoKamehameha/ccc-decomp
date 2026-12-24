#include "game/game_camera.h"

extern "C" void GameCamera_HaltShake(GameCamera *camera)
{
    if (camera->shakeFrame != -1 && camera->shakeMode != 4) {
        camera->eye = camera->shakeEye;
        camera->target = camera->shakeTarget;
    }
    unsigned int flags = camera->flags;
    camera->shakeFrame = -1;
    camera->shakeFrames = -1;
    ((volatile GameCamera *)camera)->shakeForever = 0;
    camera->flags = flags | 0x20;
}
