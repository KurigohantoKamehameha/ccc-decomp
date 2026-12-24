#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_SetNear(GameCamera *camera, float arg1)
{
    Camera_SetNear(&camera->camera, arg1);
}
