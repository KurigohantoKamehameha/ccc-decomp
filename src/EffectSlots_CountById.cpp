#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"

struct Count {
    int v;
};

extern "C" EffectSlot g_EffectSlots[0x24];

int EffectSlots_CountById(int id, int arg1, int arg2, int arg3)
{
    int n = 0;
    for (int i = 0; i < 0x24; i++) {
        if (g_EffectSlots[i].effect && g_EffectSlots[i].effect->key == id)
            n++;
    }
    Count c;
    c.v = n;
    return c.v;
}
