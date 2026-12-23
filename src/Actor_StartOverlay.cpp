#include "game/actor.h"

extern "C" void Actor_StartOverlay(struct Actor *s, int a, int b, int c, int d){ s->overlayState = 1; s->overlayMode = b; s->overlayFrom = c; s->overlayTo = d; s->overlayTime = 0.0f; s->overlayLength = (float)a; }
