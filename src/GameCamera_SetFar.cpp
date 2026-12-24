#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_SetFar(GameCamera *camera, float arg1)
{
    Camera_SetFar(&camera->camera, arg1);
}
