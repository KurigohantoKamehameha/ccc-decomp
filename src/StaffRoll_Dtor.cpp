#include "game/layout.h"
#include "game/staff_roll.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/staff_roll_funcs.h"
#include "game/staff_roll_state_funcs.h"
#include "game/task_funcs.h"
extern "C" char StaffRoll_vtable[1];

void StaffRoll_Dtor(StaffRoll *roll, int f)
{
    if (roll) {
        roll->vtable = (void *)StaffRoll_vtable;
        StaffRollState_Dtor(((char *)&roll->state), 2);
        Layout_Delete(&roll->layoutB0, 2);
        Layout_Delete(&roll->layout, 2);
        Task_Dtor((Task *)roll, 0);
        if (f & 1)
            Mem_Free(roll);
    }
}
