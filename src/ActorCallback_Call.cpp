#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"

void ActorCallback_Call(ActorCallback *callback, int p1, int p2, int p3, int p4)
{
    if (!(callback->handler == 0)) {
        ((int (*)(int, int, int, int, int, int, int, int))(callback->handler))(
            callback->owner, p1, p2, p3, p4, callback->handler, p3, p4);
    }
}
