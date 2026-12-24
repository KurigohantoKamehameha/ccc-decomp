#include "game/game_camera.h"

extern "C" void Camera_SetNear(void *);

extern "C" void GameCamera_SetNear(GameCamera *camera, float arg1)
{
    Camera_SetNear(((char *)&camera->camera));
}
