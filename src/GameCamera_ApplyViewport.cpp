#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_ApplyViewport(GameCamera *camera, int arg1)
{
    Camera_ApplyViewport(&camera->camera);
}
