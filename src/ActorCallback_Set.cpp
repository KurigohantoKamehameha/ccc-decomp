#include "game/actor_callback.h"

extern "C" void ActorCallback_Set(ActorCallback *callback, int owner, int handler)
{
    callback->owner = owner;
    callback->handler = handler;
}
