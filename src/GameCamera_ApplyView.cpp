#include "game/game_camera.h"

extern "C" void Camera_ApplyView(void *);

extern "C" void GameCamera_ApplyView(GameCamera *camera)
{
    Camera_ApplyView(((char *)&camera->camera));
}
