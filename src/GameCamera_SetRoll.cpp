#include "game/game_camera.h"

extern "C" void GameCamera_SetRoll(GameCamera *camera, float roll)
{
    camera->camera.roll = roll;
    camera->roll = roll;
    camera->camera.dirty = (camera->camera.dirty | 2);
}
