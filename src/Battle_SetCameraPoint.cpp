#include "game/battle.h"

extern "C" void Battle_SetCameraPoint(struct Battle *s, int a, int b, float x, float y, float z){ s->f388 = a; s->f38C = b; s->f390 = x; s->f394 = y; s->f398 = z; }
