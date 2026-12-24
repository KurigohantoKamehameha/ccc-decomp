#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

void GameCamera_StartShakeEx(
    GameCamera *camera, int mode, int duration, float first, float second, float c, float d, float e, float f)
{
    GameCamera_StartShake(camera, mode, duration, first, second);
    camera->f514 = e;
    camera->f518 = f;
    camera->f51C = c;
    camera->f520 = d;
    camera->flags |= 0x20;
}
