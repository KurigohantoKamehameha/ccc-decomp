#include "game/sound.h"

extern "C" void Sound_QueueSe(Sound* s, int a, int b, unsigned char c, int d, int e, int f){ s->queuedSe = a; s->queueDelay = b; s->f19C70 = c; s->f19C74 = d; s->queuedVolume = e; s->queuedPan = f; }
