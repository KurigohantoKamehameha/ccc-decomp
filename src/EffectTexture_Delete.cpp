#include "game/effect_heap_funcs.h"
#include "game/effect_texture_funcs.h"

void EffectTexture_Delete(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectHeap_Free((void *)p0);
    return;
}
