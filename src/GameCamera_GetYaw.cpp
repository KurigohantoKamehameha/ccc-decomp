#include "game/game_camera.h"

extern "C" void Camera_GetYaw(void *);

extern "C" void GameCamera_GetYaw(GameCamera *camera)
{
    Camera_GetYaw(((char *)&camera->camera));
}
