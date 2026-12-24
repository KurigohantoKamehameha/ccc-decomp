#include "game/effect_slot.h"
#include "game/effect_slots_funcs.h"
#include "game/effect_slots_globals.h"

struct P {
    void *a;
    void *b;
    void *c;

    bool Ready() const { return a && b && c; }
};

void EffectSlots_RemoveFinished(void)
{
    EffectSlot *e;
    int i;
    for (i = 0, e = g_EffectSlots; i < 0x24; i++, e++) {
        if (((P *)e->effect) && !((P *)e->effect)->Ready())
            *e = EffectSlot();
    }
}
