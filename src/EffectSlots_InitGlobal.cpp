#include "game/effect_slots_funcs.h"

extern "C" char g_EffectSlots[];
extern "C" char EffectSlot_Ctor[];
extern "C" int __vec_new(void *, int, int, void *);

int EffectSlots_InitGlobal(void)
{
    int r0 = __vec_new((&g_EffectSlots), 0x24, 0x10, (&EffectSlot_Ctor));
    return r0;
}
