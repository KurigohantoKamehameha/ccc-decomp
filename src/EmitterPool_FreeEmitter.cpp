#include "game/emitter.h"
#include "game/emitter_pool_funcs.h"

void EmitterPool_FreeEmitter(Emitter *p0)
{
    EmitterPool_FreeIndex(p0->id);
}
