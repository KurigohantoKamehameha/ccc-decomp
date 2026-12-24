#include "game/emitter.h"

extern "C" int EmitterPool_FreeIndex(int);

extern "C" void EmitterPool_FreeEmitter(Emitter *p0)
{
    EmitterPool_FreeIndex(p0->id);
}
