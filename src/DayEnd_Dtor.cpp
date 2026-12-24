#include "game/funcs.h"
#include "game/day_end.h"
extern "C" char DayEnd_vtable[1];
extern "C" void DayEndState_Dtor(void *, int);

extern "C" void DayEnd_Dtor(DayEnd *dayEnd, int f)
{
    if (dayEnd) {
        dayEnd->vtable = DayEnd_vtable;
        DayEndState_Dtor(dayEnd->state, 2);
        Layout_Delete((int)(((char *)&dayEnd->layout)), 2);
        Task_Dtor(dayEnd, 0);
        if (f & 1)
            Mem_Free(dayEnd);
    }
}
