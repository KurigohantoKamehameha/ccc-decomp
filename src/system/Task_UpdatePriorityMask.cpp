#include "game/task_funcs.h"
#include "game/task_internal.h"

void Task_UpdatePriorityMask(Task *task, int id, bool on)
{
    if (task->parent) {
        if (!on) {
            for (int i = 0; i < 2; i++) {
                on |= task->slots[i].priority == id;
                if (on)
                    break;
            }
            for (int i = 0; i < 8; i++) {
                on |= task->flags[i].used;
                if (on)
                    break;
            }
        }
        task->parent->flags[id].used = on & 0xFF;
        Task_UpdatePriorityMask(task->parent, id, on);
    }
}
