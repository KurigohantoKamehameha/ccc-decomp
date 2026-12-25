#include "game/camera_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

float GameCamera_GetYaw(GameCamera *camera)
{
    return Camera_GetYaw(&camera->camera);
}
