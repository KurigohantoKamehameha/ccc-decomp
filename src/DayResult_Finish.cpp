#include "game/day_result_funcs.h"
#include "game/task_funcs.h"

extern "C" {
extern int g_DayResult;

void DayResult_Finish(void)
{
    if (g_DayResult != 0) {
        Task_SetEnabled((Task *)g_DayResult, 1);
        DayResult_SetState((DayResult *)g_DayResult, 1);
        *(unsigned int *)(g_DayResult + 0xa0) = *(unsigned int *)(g_DayResult + 0xa0) & 0xfffffffc;
    }
    return;
}
}
