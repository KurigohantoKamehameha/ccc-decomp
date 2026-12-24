#include "game/funcs.h"
#include "game/bpt.h"
extern "C" char Bpt_vtable[1];

extern "C" void Bpt_Dtor(struct Bpt *bpt, int f)
{
    if (bpt) {
        bpt->vtable = Bpt_vtable;
        Task_Dtor(bpt, 0);
        if (f & 1)
            Mem_Free(bpt);
    }
}
