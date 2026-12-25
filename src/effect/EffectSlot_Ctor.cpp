#include "game/effect_slot_funcs.h"

extern "C" {
void *EffectSlot_Ctor(void *arg0)
{
    signed char *new_var;
    *((int *)(new_var = ((signed char *)arg0) + 0)) = -1;
    *((int *)(((signed char *)arg0) + 4)) = 0;
    *((float *)(((signed char *)arg0) + 8)) = -1.0f;
    *((int *)(((signed char *)arg0) + 0xC)) = -1;
    return arg0;
}
}
