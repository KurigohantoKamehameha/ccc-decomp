#include "game/battle.h"

extern "C" void Battle_SetCameraPoint(struct Battle *battle, int a, int b, float x, float y, float z)
{
    battle->cameraUnit = a;
    battle->cameraPoint = b;
    battle->cameraX = x;
    battle->cameraY = y;
    battle->cameraZ = z;
}
