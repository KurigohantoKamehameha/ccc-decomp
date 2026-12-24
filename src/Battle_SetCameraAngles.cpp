#include "game/battle.h"

extern "C" void Battle_SetCameraAngles(struct Battle *s, float a, float b, float c, float d){ s->f39C = a; s->f3A0 = b; s->f3A4 = c; s->f3A8 = d; }
