#include "game/game_camera.h"

extern "C" int Camera_SetFov(void*);
extern "C" int GameCamera_SetFov(GameCamera *camera, float x0)
{
    camera->fov = x0;
    int result = Camera_SetFov(((char *)&camera->camera));
    return result;
}
