#include "game/task_funcs.h"
#include "game/task_internal.h"

void Task_SetEnabled(Task *task, unsigned char enabled)
{
    int i;
    for (i = 0; i < 2; i++)
        task->slots[i].active = enabled;
}
