#include "game/game_camera.h"

extern "C" void GameCamera_SetRoll(GameCamera *camera, float x0)
{
    camera->camera.roll = x0;
    camera->roll = x0;
    camera->camera.dirty = (camera->camera.dirty | 2);
}
