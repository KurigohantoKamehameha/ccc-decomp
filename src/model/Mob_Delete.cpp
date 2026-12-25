#include "game/mob.h"
#include "game/mem_funcs.h"

extern "C" void Mob_Delete(Mob *o)
{
    if (o) {
        if (o->packs)
            Mem_FreeHeap3(o->packs);
        if (!(o->flags & 0x10) && o->keys)
            Mem_FreeHeap3(o->keys);
        Mem_Free(o);
    }
}
