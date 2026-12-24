#include "game/effect_slot.h"

struct Count {
    int v;
};

extern "C" EffectSlot g_EffectSlots[0x24];

extern "C" int EffectSlots_CountById(int id, int arg1, int arg2, int arg3)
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
