#include "game/game_camera.h"
#include "game/camera_funcs.h"
#include "game/game_camera_funcs.h"

void GameCamera_ApplyToCamera(GameCamera *camera)
{
    Camera_SetEye(&camera->camera, (const Vec3W *)&camera->eye);
    Camera_SetTarget(&camera->camera, (const Vec3W *)&camera->target);
    Camera_GetProjection(&camera->camera);
    Camera_GetView(&camera->camera);
}
