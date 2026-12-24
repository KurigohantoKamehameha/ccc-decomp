#include "game/day_result_funcs.h"
#include "game/task_funcs.h"

extern "C" {
void DayResult_UpdateClose(DayResult *dayResult)
{
    int temp_a0;
    temp_a0 = *((int *)(((signed char *)dayResult) + 0xAC));
    switch (temp_a0) {
    case 0:
        *((int *)(((signed char *)dayResult) + 0xAC)) = 0xA;
        return;
        return;

    case 10:
        Task_SetEnabled((Task *)dayResult, 0);
        *((int *)(((signed char *)dayResult) + 0xA0)) = (int)((*((int *)(((signed char *)dayResult) + 0xA0))) | 1);
    }
}
}
