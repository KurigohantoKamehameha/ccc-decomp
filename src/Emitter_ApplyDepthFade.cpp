#include "game/emitter.h"
#include "game/emitter_funcs.h"

extern "C" {
void Emitter_ApplyDepthFade(Emitter *o, float t, unsigned char *a)
{
    signed char f = o->flags;
    if ((f & 0x40) && t <= 0.0f && t > o->fadeInStart) {
        float k = 1.0f - (t - o->fadeInStart) * o->fadeInRate;
        if (k <= 0.0f)
            k = 0.0f;
        *a = *a * k;
    } else if ((f & 0x80) && t < o->fadeOutEnd) {
        float k = 1.0f - (o->fadeOutEnd - t) * o->fadeOutRate;
        if (k <= 0.0f)
            k = 0.0f;
        *a = *a * k;
    }
}
}
