#include "game/actor_callback.h"
#include "game/actor_callback_funcs.h"
#include "game/mem_funcs.h"
extern "C" char D_08A2D488[1];

void ActorCallback_Dtor(ActorCallback *callback, int f)
{
    if (callback) {
        callback->vtable = D_08A2D488;
        if (f & 1)
            Mem_Free(callback);
    }
}
