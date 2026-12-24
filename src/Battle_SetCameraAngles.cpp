#include "game/battle.h"

extern "C" void Battle_SetCameraAngles(
    struct Battle *battle, float cameraDist, float cameraPitch, float cameraYaw, float cameraRoll)
{
    battle->cameraDist = cameraDist;
    battle->cameraPitch = cameraPitch;
    battle->cameraYaw = cameraYaw;
    battle->cameraRoll = cameraRoll;
}
