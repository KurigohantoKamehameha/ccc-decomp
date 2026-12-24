#include "game/trail.h"
#include "game/effect_heap_funcs.h"
#include "game/trail_funcs.h"

void Trail_Delete(Trail *p0)
{
    if (!(((int)p0->segments) == 0)) {
        EffectHeap_Free(p0->segments);
        p0->segments = (void *)(0);
    }
    if (!(p0 == 0)) {
        EffectHeap_Free(p0);
    }
    return;
}
