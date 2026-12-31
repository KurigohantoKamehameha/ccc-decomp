#include "game/addr.h"
#include "game/effect_handle_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_ref_funcs.h"
#include "game/vfpu_funcs.h"

Addr EffectHandle_New(void)
{
    Addr handle = (Addr)EffectHeap_New(0x4);
    sceVfpuMemset((unsigned char *)handle, 0, 0x4);
    return handle;
}

void EffectHandle_Free(Addr handle)
{
    if (handle == 0) {
        return;
    }
    EffectHeap_Free((void *)handle);
}

struct EffectRef {
    int f0;
    int f4;
    int f8;
};

void EffectRef_Clear(void *effectArg)
{
    EffectRef *ref = (EffectRef *)effectArg;
    ref->f0 = 0;
    ref->f4 = 0;
    ref->f8 = 0;
}
