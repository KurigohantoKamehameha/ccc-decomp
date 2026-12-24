#include "game/game_camera.h"

extern "C" void Camera_BuildView(void *);

extern "C" void GameCamera_BuildView(GameCamera *camera)
{
    Camera_BuildView(((char *)&camera->camera));
}
