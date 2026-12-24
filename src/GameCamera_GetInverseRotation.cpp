#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_GetInverseRotation(GameCamera *camera)
{
    Camera_GetInverseRotation(&camera->camera);
}
