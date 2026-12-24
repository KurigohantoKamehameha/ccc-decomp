#include "game/emitter.h"

extern "C" int EmitterPool_FreeIndex(int);

extern "C" int EmitterPool_FreeEmitter(Emitter *p0)
{
    int r0 = EmitterPool_FreeIndex(p0->id);
    return r0;
}
