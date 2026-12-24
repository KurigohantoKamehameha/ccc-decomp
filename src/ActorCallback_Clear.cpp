#include "game/actor_callback.h"

extern "C" void ActorCallback_Clear(ActorCallback *callback)
{
    callback->handler = 0;
    callback->owner = 0;
}
