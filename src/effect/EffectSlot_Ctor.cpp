#include "game/effect_slot_funcs.h"

extern "C" {
void *EffectSlot_Ctor(void *slot)
{
    signed char *ptr;
    *((int *)(ptr = ((signed char *)slot) + 0)) = -1;
    *((int *)(((signed char *)slot) + 4)) = 0;
    *((float *)(((signed char *)slot) + 8)) = -1.0f;
    *((int *)(((signed char *)slot) + 0xC)) = -1;
    return slot;
}
}
