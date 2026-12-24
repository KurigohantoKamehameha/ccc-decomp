#include "game/battle.h"

extern "C" void Battle_SetCameraAngles(struct Battle *battle, float a, float b, float c, float d)
{
    battle->cameraDist = a;
    battle->cameraPitch = b;
    battle->cameraYaw = c;
    battle->cameraRoll = d;
}
