#include "game/actor.h"

extern "C" int __vec_delete(void *, int, int, void *, int, int);

extern "C" void Actor_FreePartFades(Actor *actor)
{
    if (actor->partFades) {
        __vec_delete(actor->partFades, -1, 0x1C, 0, 1, 0);
        actor->partFades = 0;
    }
    actor->partFadeCount = 0;
}
