#include "game/effect_handle_funcs.h"
#include "game/effect_heap_funcs.h"

void EffectHandle_Free(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectHeap_Free((void *)p0);
    return;
}
