#include "game/funcs.h"
#include "game/protos.h"

extern "C" void FixedPool_Delete(void *p)
{
    Mem_FreeHeap3(p);
}
