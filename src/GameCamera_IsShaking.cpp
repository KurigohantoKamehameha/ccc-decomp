#include "game/game_camera.h"

extern "C" {
unsigned int GameCamera_IsShaking(GameCamera *camera)
{
    if (((camera->shakeFrames < camera->shakeFrame) && (camera->shakeForever == '\0')) ||
        ((camera->shakeFrame == -1 && (camera->shakeForever == '\0')))) {
        return 0;
    }
    return 1;
}
}
