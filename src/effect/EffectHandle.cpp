#include "game/effect_handle_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/vfpu_funcs.h"

int EffectHandle_New(void)
{
    int handle = (int)EffectHeap_New(0x4);
    sceVfpuMemset((unsigned char *)handle, 0, 0x4);
    return handle;
}

void EffectHandle_Free(int handle)
{
    if (handle == 0) {
        return;
    }
    EffectHeap_Free((void *)handle);
}
