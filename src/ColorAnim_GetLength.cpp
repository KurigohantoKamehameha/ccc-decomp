#include "game/color_anim.h"
#include "game/anim_timing.h"

extern "C" float ColorAnim_GetLength(ColorAnim *r)
{
    AnimTiming *k = ((AnimTiming *)r->data);
    if (!k)
        return 0.0f;
    return (k->frameCount - 1.0f) * k->frameTime;
}
