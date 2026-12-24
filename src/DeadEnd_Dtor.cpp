#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/dead_end_state_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
extern "C" char DeadEnd_vtable[1];

void DeadEnd_Dtor(DeadEnd *end, int f)
{
    if (end) {
        end->vtable = DeadEnd_vtable;
        DeadEndState_Dtor(((char *)&end->state), 2);
        Surface_Dtor(&end->image, 2);
        Task_Dtor((Task *)end, 0);
        if (f & 1)
            Mem_Free(end);
    }
}
