#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_ApplyProjection(GameCamera *camera)
{
    Camera_ApplyProjection(((char *)&camera->camera));
}
