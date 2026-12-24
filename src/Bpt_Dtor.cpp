#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char Bpt_vtable[1];

void Bpt_Dtor(Bpt *bpt, int f)
{
    if (bpt) {
        bpt->vtable = Bpt_vtable;
        Task_Dtor((Task *)bpt, 0);
        if (f & 1)
            Mem_Free(bpt);
    }
}
