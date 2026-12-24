#include "game/day_result_funcs.h"
#include "game/task_funcs.h"
#include "game/day_result_globals.h"

extern "C" {

void DayResult_Finish(void)
{
    if ((*(int *)&g_DayResult) != 0) {
        Task_SetEnabled((Task *)(*(int *)&g_DayResult), 1);
        DayResult_SetState((DayResult *)(*(int *)&g_DayResult), 1);
        *(unsigned int *)((*(int *)&g_DayResult) + 0xa0) = *(unsigned int *)((*(int *)&g_DayResult) + 0xa0) & 0xfffffffc;
    }
    return;
}
}
