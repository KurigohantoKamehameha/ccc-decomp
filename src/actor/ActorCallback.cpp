#include "game/addr.h"
#include "game/unsized.h"
#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
extern int ActorCallback_vtable;
extern char D_08A2D488[UNSIZED];
}

ActorCallback *ActorCallback_Ctor(ActorCallback *callback)
{
    callback->vtable = &ActorCallback_vtable;
    callback->owner = 0;
    callback->handler = 0;
    return callback;
}

void ActorCallback_Dtor(ActorCallback *callback, int f)
{
    if (callback) {
        callback->vtable = D_08A2D488;
        if (f & 1)
            Mem_Free(callback);
    }
}

void ActorCallback_Set(ActorCallback *callback, Actor *owner, Addr handler)
{
    callback->owner = (Addr)owner;
    callback->handler = handler;
}

void ActorCallback_Clear(ActorCallback *callback)
{
    callback->handler = 0;
    callback->owner = 0;
}

void ActorCallback_Call(ActorCallback *callback, int arg1, int arg2, int arg3, int arg4)
{
    if (!(callback->handler == 0)) {
        ((int (*)(Addr, Addr, Addr, Addr, Addr, Addr, Addr, Addr))AS_POINTER(callback->handler))(
            callback->owner, arg1, arg2, arg3, arg4, callback->handler, arg3, arg4);
    }
}
