#include "game/task_funcs.h"

void Task_RunAll(void *a, void *b)
{
    int i;
    for (i = 0; i < 8; i++)
        Task_RunPriority((Task *)a, (int)b, i);
}
