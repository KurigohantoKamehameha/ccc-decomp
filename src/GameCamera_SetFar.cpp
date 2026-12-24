#include "game/game_camera.h"

extern "C" void Camera_SetFar(void *);

extern "C" void GameCamera_SetFar(GameCamera *camera, float arg1)
{
    Camera_SetFar(((char *)&camera->camera));
}
