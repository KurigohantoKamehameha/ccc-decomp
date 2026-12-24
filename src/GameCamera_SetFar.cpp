#include "game/game_camera.h"

extern "C" void Camera_SetFar(void *);

extern "C" void GameCamera_SetFar(GameCamera *camera)
{
    Camera_SetFar(((char *)&camera->camera));
}
