#include "game/game_camera.h"

void GameCamera_StartShake(GameCamera *, float, float);
void GameCamera_StartShakeEx(GameCamera *o, float a, float b, float c, float d, float e, float f)
{
    GameCamera_StartShake(o, a, b);
    o->f514 = e; o->f518 = f; o->f51C = c; o->f520 = d;
    o->flags |= 0x20;
}
