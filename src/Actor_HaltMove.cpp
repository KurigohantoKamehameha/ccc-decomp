#include "game/actor.h"

extern "C" void Actor_HaltMove(Actor *actor)
{
    actor->moving = 0;
    actor->moveTime = 0.0f;
    actor->moveFlags = (actor->moveFlags & ~(ACTOR_MOVE_POSITION | ACTOR_MOVE_TURN));
}
