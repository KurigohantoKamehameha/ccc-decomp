#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_GetNear(GameCamera *camera)
{
    Camera_GetNear(&camera->camera);
}
