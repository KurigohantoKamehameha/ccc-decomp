#include "game/task_internal.h"

struct Obj {
    char p[0x44];
    virtual void v0(int);
};

extern "C" void Task_DeleteChildren(Task *task)
{
    int i;
    while (task->children.size()) {
        List<Task *>::iterator it = task->children.end();
        --it;
        if (*it)
            ((Obj *)*it)->v0(3);
    }
    for (i = 0; i < 8; i++)
        task->flags[i].used = 0;
}
