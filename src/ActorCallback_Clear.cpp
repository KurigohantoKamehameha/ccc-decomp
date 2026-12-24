#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"

void ActorCallback_Clear(ActorCallback *callback)
{
    callback->handler = 0;
    callback->owner = 0;
}
