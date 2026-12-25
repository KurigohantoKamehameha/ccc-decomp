#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/task_internal.h"
#include "game/task_list_funcs.h"

extern "C" int g_TaskDtorDepth;

void Task_Dtor(Task *task, int flags)
{
    if (task) {
        task->vt = &Task_vtable;
        g_TaskDtorDepth++;
        Task_DeleteChildren(task);
        if (task->parent) {
            List<Task *>::iterator iter;
            iter = task->parent->children.begin();
            while (iter != task->parent->children.end()) {
                if (*iter == task) {
                    task->parent->children.erase(iter);
                    break;
                }
                ++iter;
            }
        }
        g_TaskDtorDepth--;
        task->magic = 0;
        if (&task->children) {
            TaskList_Clear((ListHead *)&task->children);
            if (task->children.head)
                Mem_Free(task->children.head);
        }
        if (flags & 1)
            Mem_Free(task);
    }
}
