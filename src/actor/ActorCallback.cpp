#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"
#include "game/mem_funcs.h"

extern "C" {
extern int ActorCallback_vtable;
extern char D_08A2D488[1];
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

void ActorCallback_Set(ActorCallback *callback, Actor *owner, int handler)
{
    callback->owner = (int)owner;
    callback->handler = handler;
}

void ActorCallback_Clear(ActorCallback *callback)
{
    callback->handler = 0;
    callback->owner = 0;
}

void ActorCallback_Call(ActorCallback *callback, int p1, int p2, int p3, int p4)
{
    if (!(callback->handler == 0)) {
        ((int (*)(int, int, int, int, int, int, int, int))(callback->handler))(
            callback->owner, p1, p2, p3, p4, callback->handler, p3, p4);
    }
}
