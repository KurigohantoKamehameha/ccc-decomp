#include "game/game_camera.h"

extern "C" float GameCamera_GetRoll(GameCamera *camera)
{
    return camera->roll;
}
