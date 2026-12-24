#include "game/battle.h"

extern "C" void Battle_SetCameraAngles(struct Battle *s, float a, float b, float c, float d){ s->cameraDist = a; s->cameraPitch = b; s->cameraYaw = c; s->cameraRoll = d; }
