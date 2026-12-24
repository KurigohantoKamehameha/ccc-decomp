#include "game/funcs.h"
#include "game/day_end.h"
extern "C" char DayEnd_vtable[1];
extern "C" void DayEndState_Dtor(void *, int);

extern "C" void DayEnd_Dtor(struct DayEnd *t, int f)
{
    if (t) {
        t->vtable = DayEnd_vtable;
        DayEndState_Dtor(t->state, 2);
        Layout_Delete((int)(((char *)&t->layout)), 2);
        Task_Dtor(t, 0);
        if (f & 1)
            Mem_Free(t);
    }
}
