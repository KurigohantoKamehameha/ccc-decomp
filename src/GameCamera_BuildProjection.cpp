#include "game/game_camera.h"

extern "C" void Camera_BuildProjection(void *);

extern "C" void GameCamera_BuildProjection(GameCamera *camera)
{
    Camera_BuildProjection(((char *)&camera->camera));
}
