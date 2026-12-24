#include "game/trail.h"

extern "C" int EffectHeap_Free(int);

extern "C" void Trail_Delete(Trail *p0)
{
    if (!(((int)p0->segments) == 0)) {
        EffectHeap_Free(((int)p0->segments));
        p0->segments = (void *)(0);
    }
    if (!(p0 == 0)) {
        EffectHeap_Free((int)p0);
    }
    return;
}
