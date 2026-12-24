#include "game/effect_handle_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/vfpu_funcs.h"

int EffectHandle_New(void)
{
    int r0 = (int)EffectHeap_New(0x4);
    sceVfpuMemset((unsigned char *)r0, 0, 0x4);
    return r0;
}
