#include "game/game_camera.h"

extern "C" unsigned char GameCamera_IsMoveDone(GameCamera *camera)
{
    return camera->moveDone;
}
