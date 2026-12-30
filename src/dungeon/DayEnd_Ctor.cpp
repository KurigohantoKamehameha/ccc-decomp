#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/day_end_globals.h"
#include "game/day_end_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

extern "C" {
extern const ScreenStateFunc DayEnd_LoadAssets_method;
}

DayEnd *DayEnd_Ctor(DayEnd *dayEnd)
{
    Task_Ctor((Task *)dayEnd, 0);
    dayEnd->vtable = &DayEnd_vtable;
    Layout_Init(&dayEnd->layout);
    DayEndState_Ctor((ScreenState *)dayEnd->state);
    dayEnd->seHandle = 0;
    dayEnd->finished = 0;
    Task_AddChild(g_RootTask, (Task *)dayEnd);
    Task_SetPriority((Task *)dayEnd, 7);
    DayEnd_SetState((ScreenState *)dayEnd->state, DayEnd_LoadAssets_method, false);
    return dayEnd;
}
