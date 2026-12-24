#include "game/game_camera.h"

extern "C" float GameCamera_GetFov(GameCamera *camera)
{
    return camera->fov;
}
