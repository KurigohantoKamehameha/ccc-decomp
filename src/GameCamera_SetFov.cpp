#include "game/game_camera.h"

extern "C" int Camera_SetFov(void *);

extern "C" int GameCamera_SetFov(GameCamera *camera, float fov)
{
    camera->fov = fov;
    int result = Camera_SetFov(((char *)&camera->camera));
    return result;
}
