#include "game/actor_callback.h"
struct Actor;

extern "C" void ActorCallback_Set(ActorCallback *callback, Actor *owner, int handler)
{
    callback->owner = (int)owner;
    callback->handler = handler;
}
