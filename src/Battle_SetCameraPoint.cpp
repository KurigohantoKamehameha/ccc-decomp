#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_SetCameraPoint(Battle *battle, int cameraUnit, int cameraPoint, float cameraX, float cameraY, float cameraZ)
{
    battle->cameraUnit = cameraUnit;
    battle->cameraPoint = cameraPoint;
    battle->cameraX = cameraX;
    battle->cameraY = cameraY;
    battle->cameraZ = cameraZ;
}
