#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_BuildView(GameCamera *camera)
{
    Camera_BuildView(&camera->camera);
}
