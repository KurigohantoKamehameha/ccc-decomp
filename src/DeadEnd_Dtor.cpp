#include "game/funcs.h"
#include "game/protos.h"
#include "game/dead_end.h"
extern "C" char DeadEnd_vtable[1];
extern "C" void DeadEndState_Dtor(void *, int);

extern "C" void DeadEnd_Dtor(struct DeadEnd *end, int f)
{
    if (end) {
        end->vtable = DeadEnd_vtable;
        DeadEndState_Dtor(((char *)&end->state), 2);
        Surface_Dtor(((char *)&end->image), 2);
        Task_Dtor(end, 0);
        if (f & 1)
            Mem_Free(end);
    }
}
