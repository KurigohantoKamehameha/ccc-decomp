#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"

extern "C" char EffectSlot_Ctor[];
extern "C" int __vec_new(void *, int, int, void *);

void EffectSlots_InitGlobal(void)
{
    __vec_new((&g_EffectSlots), 0x24, 0x10, (&EffectSlot_Ctor));
}
