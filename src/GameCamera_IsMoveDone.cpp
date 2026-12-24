#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

unsigned char GameCamera_IsMoveDone(GameCamera *camera)
{
    return camera->moveDone;
}
