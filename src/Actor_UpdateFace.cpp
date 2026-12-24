#include "game/actor_funcs.h"

void Actor_UpdateFace(Actor *actor)
{
    Actor_UpdateBlink(actor);
    Actor_UpdateMouth(actor);
    Actor_UpdateAnimPaks(actor);
}
