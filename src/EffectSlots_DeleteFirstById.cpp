#include "game/effect.h"

struct Slot {
    int id;
    Effect *o;
    float f;
    int x;
    Slot() : id(-1), o(0), f(-1.0f), x(-1) {}
};
extern "C" Slot g_EffectSlots[1];
extern "C" void Effect_Delete(Effect *);
extern "C" void EffectSlots_DeleteFirstById(int key) {
    int i;
    Slot *e;
    for (i = 0, e = g_EffectSlots; i < 36; i++, e++) {
        if (e->o && e->o->key2 == key) {
            Effect_Delete(e->o);
            *e = Slot();
            break;
        }
    }
}
