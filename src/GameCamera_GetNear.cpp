#include "game/camera_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

float GameCamera_GetNear(GameCamera *camera)
{
    return Camera_GetNear(&camera->camera);
}
