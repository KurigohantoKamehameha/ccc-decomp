#include "game/game_camera.h"

extern "C" void Camera_SetNear(void *);

extern "C" void GameCamera_SetNear(GameCamera *camera)
{
    Camera_SetNear(((char *)&camera->camera));
}
