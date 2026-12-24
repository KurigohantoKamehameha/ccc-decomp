#include "game/emitter.h"
#include "game/elem_funcs.h"
#include "game/emitter_pool_funcs.h"

extern "C" {
int Emitter_Setup(Emitter *, int, int, short, unsigned char, int);

int EmitterPool_New(int a, EmitterEntry *emitterEntry, short c, unsigned char d, int e)
{
    Emitter *o = Elem_NewOrFail();
    if (o) {
        if (Emitter_Setup(o, a, (int)emitterEntry, c, d, e))
            return o->id;
        EmitterPool_FreeEmitter(o);
    }
    return -1;
}
}
