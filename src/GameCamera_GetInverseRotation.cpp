#include "game/game_camera.h"

extern "C" void Camera_GetInverseRotation(void *);

extern "C" void GameCamera_GetInverseRotation(GameCamera *camera)
{
    Camera_GetInverseRotation(((char *)&camera->camera));
}
