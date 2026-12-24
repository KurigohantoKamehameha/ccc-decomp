#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

extern "C" {
void GameCamera_StartShake(GameCamera *, float, float);

void GameCamera_StartShakeEx(GameCamera *camera, float a, float b, float c, float d, float e, float f, float arg7, float arg8)
{
    GameCamera_StartShake(camera, a, b);
    camera->f514 = e;
    camera->f518 = f;
    camera->f51C = c;
    camera->f520 = d;
    camera->flags |= 0x20;
}
}
