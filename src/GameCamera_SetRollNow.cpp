#include "game/game_camera_funcs.h"

void GameCamera_SetRollNow(int camera, float arg1)
{
    GameCamera_SetRoll((GameCamera *)camera, arg1);
    GameCamera_StepRoll((GameCamera *)camera);
    GameCamera_BuildView((GameCamera *)camera);
}
