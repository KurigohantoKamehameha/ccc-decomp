#include "game/task_internal.h"

extern "C" {
void Task_UpdatePriorityMask(Task *task, int id, int on);

void Task_SetPriority(Task *task, int priority)
{
    int i;
    int var_s3;
    Task *root;
    Task *cursor;
    task = task;
    i = 0;
    root = task;
    do {
        task->slots[0].priority = priority;
        i += 1;
        task = (Task *)((char *)task + 8);
    } while (i < 2);
    var_s3 = 0;
    cursor = root;
    do {
        Task_UpdatePriorityMask(root, priority, (cursor->flags[0].used | (priority == var_s3)) != 0);
        var_s3 += 1;
        cursor = (Task *)((char *)cursor + 2);
        if (!cursor) {
        }
    } while (var_s3 < 8);
}
}
