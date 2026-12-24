#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/day_end_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/day_end_globals.h"

void DayEnd_Dtor(DayEnd *dayEnd, int f)
{
    if (dayEnd) {
        dayEnd->vtable = DayEnd_vtable;
        DayEndState_Dtor(dayEnd->state, 2);
        Layout_Delete((Layout *)(int)(((char *)&dayEnd->layout)), 2);
        Task_Dtor((Task *)dayEnd, 0);
        if (f & 1)
            Mem_Free(dayEnd);
    }
}
