#include "game/game_camera.h"

extern "C" void Camera_ApplyProjection(void *);

extern "C" void GameCamera_ApplyProjection(GameCamera *camera)
{
    Camera_ApplyProjection(((char *)&camera->camera));
}
