#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"

extern "C" {
extern EffectSlot g_EffectSlots[0x24];

Effect *EffectSlots_GetById(int key, int n, int arg2, int arg3)
{
    int k = 0;
    Effect *r = 0;
    int i;
    for (i = 0; i < 0x24; i++) {
        Effect *o = g_EffectSlots[i].effect;
        if (o == 0)
            continue;
        if (o->key != key)
            continue;
        if (k == n) {
            r = o;
            break;
        }
        k++;
    }
    return r;
}
}
