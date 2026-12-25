#include "game/task_funcs.h"
#include "game/task_internal.h"

int Task_GetChild(Task *task, int index)
{
    List<Task *>::iterator iter = task->children.begin();
    for (int i = 0; i < index; i++)
        ++iter;
    return (int)*iter;
}
