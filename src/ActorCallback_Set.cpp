#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"

void ActorCallback_Set(ActorCallback *callback, Actor *owner, int handler)
{
    callback->owner = (int)owner;
    callback->handler = handler;
}
