#include "game/battle.h"

extern "C" void Battle_SetCameraPoint(struct Battle *s, int a, int b, float x, float y, float z){ s->cameraUnit = a; s->cameraPoint = b; s->cameraX = x; s->cameraY = y; s->cameraZ = z; }
