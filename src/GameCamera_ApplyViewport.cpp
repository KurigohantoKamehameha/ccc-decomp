#include "game/funcs.h"
#include "game/game_camera.h"

extern "C" void GameCamera_ApplyViewport(GameCamera *camera)
{
    Camera_ApplyViewport(((char *)&camera->camera));
}
