#include "game/task_funcs.h"
#include "game/task_internal.h"

unsigned char Task_IsEnabled(Task *task)
{
    unsigned char result = 0;
    int i;
    for (i = 0; i < 2; i++)
        result = result || task->slots[i].active;
    return result;
}
