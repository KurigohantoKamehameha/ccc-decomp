#include "game/stl.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/task_list_funcs.h"
#include "game/task_globals.h"

struct Reg {
    int magic;
    List<Task *> l;
};

struct Task {
    int magic;
    List<int> l;
    char p8[8];
    Reg *parent;
    char p14[0x44 - 0x14];
    void *vt;
};

extern "C" int D_08A29A4C;

void Task_Dtor(Task *task, int flags)
{
    if (task) {
        task->vt = &Task_vtable;
        D_08A29A4C++;
        Task_DeleteChildren(task);
        if (task->parent) {
            List<Task *>::iterator iter;
            iter = task->parent->l.begin();
            while (iter != task->parent->l.end()) {
                if (*iter == task) {
                    task->parent->l.erase(iter);
                    break;
                }
                ++iter;
            }
        }
        D_08A29A4C--;
        task->magic = 0;
        if (&task->l) {
            TaskList_Clear((ListHead *)&task->l);
            if (task->l.head)
                Mem_Free(task->l.head);
        }
        if (flags & 1)
            Mem_Free(task);
    }
}
