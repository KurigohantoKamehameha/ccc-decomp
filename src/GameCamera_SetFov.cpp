#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

extern "C" int Camera_SetFov(void *);

int GameCamera_SetFov(GameCamera *camera, float fov)
{
    camera->fov = fov;
    int result = Camera_SetFov(((char *)&camera->camera));
    return result;
}
