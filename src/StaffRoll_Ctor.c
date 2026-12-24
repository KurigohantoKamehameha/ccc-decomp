#include "game/screen_state.h"
#include "game/layout.h"
#include "game/staff_roll.h"
#include "game/layout_funcs.h"
#include "game/staff_roll_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/staff_roll_globals.h"

extern const ScreenStateFunc StaffRoll_LoadPack_method;
unsigned int *StaffRollState_Ctor(unsigned int *param_1);

int StaffRoll_Ctor(StaffRoll *roll)
{
    int iVar1;
    unsigned int uVar2;

    Task_Ctor(roll, 0);
    roll->vtable = &StaffRoll_vtable;
    Layout_Init((Layout *)((char *)&roll->layout));
    Layout_Init((Layout *)((char *)&roll->layoutB0));
    StaffRollState_Ctor((char *)&roll->state);
    roll->page = 0;
    roll->frame = 0;
    roll->effectCount = 0;
    uVar2 = 0;
    iVar1 = roll;
    do {
        *(unsigned int *)(iVar1 + 0x130) = 0;
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 4;
    } while (uVar2 < 7);
    Task_AddChild(g_RootTask, roll);
    Task_SetPriority(roll, 2);
    StaffRoll_SetState((char *)&roll->state, StaffRoll_LoadPack_method, 0);
    return roll;
}
