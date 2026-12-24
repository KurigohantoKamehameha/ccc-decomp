#include "game/game_camera.h"

extern "C" int Camera_SetEye(int, int);
extern "C" int Camera_SetTarget(int, int);
extern "C" int Camera_GetProjection(int);
extern "C" int Camera_GetView(int);

extern "C" int GameCamera_ApplyToCamera(GameCamera *camera)
{
    Camera_SetEye(((int)&camera->camera), ((int)&camera->eye));
    Camera_SetTarget(((int)&camera->camera), ((int)&camera->target));
    Camera_GetProjection(((int)&camera->camera));
    int result = Camera_GetView(((int)&camera->camera));
    return result;
}
