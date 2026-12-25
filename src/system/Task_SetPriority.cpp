#include "game/task_internal.h"

extern "C" {
void Task_UpdatePriorityMask(Task *task, int id, int on);

void Task_SetPriority(Task *task, int priority)
{
    int i;
    int slot;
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
    slot = 0;
    cursor = root;
    do {
        Task_UpdatePriorityMask(root, priority, (cursor->flags[0].used | (priority == slot)) != 0);
        slot += 1;
        cursor = (Task *)((char *)cursor + 2);
        if (!cursor) {
        }
    } while (slot < 8);
}
}
