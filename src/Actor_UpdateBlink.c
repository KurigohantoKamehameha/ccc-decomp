#include "game/actor.h"

void Actor_BlinkTexture(Actor *);
void Actor_BlinkBone(Actor *);
void Actor_BlinkShape(Actor *);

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
