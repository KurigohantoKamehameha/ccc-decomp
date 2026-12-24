#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int ActorCallback_vtable;

ActorCallback *ActorCallback_Ctor(ActorCallback *callback)
{
    callback->vtable = &ActorCallback_vtable;
    callback->owner = 0;
    callback->handler = 0;
    return callback;
}

#ifdef __cplusplus
}
#endif
