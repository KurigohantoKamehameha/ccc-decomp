#include "game/battle.h"
#include "game/battle_funcs.h"

void Battle_SetCameraAngles(Battle *battle, float cameraDist, float cameraPitch, float cameraYaw, float cameraRoll)
{
    battle->cameraDist = cameraDist;
    battle->cameraPitch = cameraPitch;
    battle->cameraYaw = cameraYaw;
    battle->cameraRoll = cameraRoll;
}
