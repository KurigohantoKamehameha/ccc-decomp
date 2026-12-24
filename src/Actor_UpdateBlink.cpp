#include "game/actor_funcs.h"

extern "C" {
void Actor_UpdateBlink(Actor *actor)
{
    if (actor->settings) {
        unsigned int flags = actor->settings->flags;
        if (flags & 0x10) {
            Actor_BlinkTexture(actor);
        } else if (flags & 0x4000) {
            Actor_BlinkBone(actor);
        } else if (flags & 0x10000) {
            Actor_BlinkShape(actor);
        }
    }
}
}
