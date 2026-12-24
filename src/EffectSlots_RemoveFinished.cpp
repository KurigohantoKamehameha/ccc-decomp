#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"

struct P {
    void *a;
    void *b;
    void *c;

    bool Ready() const { return a && b && c; }
};

extern "C" EffectSlot g_EffectSlots[0x24];

void EffectSlots_RemoveFinished(int arg0, int arg1, int arg2, int arg3)
{
    EffectSlot *e;
    int i;
    for (i = 0, e = g_EffectSlots; i < 0x24; i++, e++) {
        if (((P *)e->effect) && !((P *)e->effect)->Ready())
            *e = EffectSlot();
    }
}
