#include "game/sound.h"
#include "game/sound_funcs.h"

void Sound_QueueSe(Sound *s, int a, int b, unsigned char c, int d, int e, int f)
{
    s->queuedSe = a;
    s->queueDelay = b;
    s->queuedSingle = c;
    s->queuedFade = d;
    s->queuedVolume = e;
    s->queuedPan = f;
}
