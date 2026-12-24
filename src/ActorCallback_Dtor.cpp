#include "game/funcs.h"
#include "game/actor_callback.h"
extern "C" char D_08A2D488[1];

extern "C" void ActorCallback_Dtor(struct ActorCallback *callback, int f)
{
    if (callback) {
        callback->vtable = D_08A2D488;
        if (f & 1)
            Mem_Free(callback);
    }
}
