#include "game/effect_heap_funcs.h"
#include "game/effect_list_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void EffectList_Create(unsigned int *param_1, int param_2)
{
    unsigned int uVar1;

    uVar1 = (unsigned int)EffectHeap_New(param_2 * 0x170);
    *param_1 = uVar1;
    sceVfpuMemset((unsigned char *)uVar1, 0, param_2 * 0x170);
    param_1[1] = param_2;
    param_1[2] = 0;
    return;
}
}
