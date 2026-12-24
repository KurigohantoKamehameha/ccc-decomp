#include "game/stl.h"
#include "game/task_funcs.h"
struct E8 {
    int a;
    int b;
};

struct B2 {
    unsigned char a;
    bool b;
};

struct Task {
    int a;
    List<Task *> l;
    List<Task *>::iterator i1, i2;
    Task *parent;
    B2 flags[8];
    int p24;
    E8 e[2];
};

extern "C" void Task_AddChild(Task *task, Task *child)
{
    int i, j;
    task->l.push_back(child);
    task->i1 = task->l.end();
    task->i2 = task->l.end();
    child->parent = task;
    for (i = 0; i < 2; i++) {
        child->e[i].a = task->e[i].a;
        for (j = 0; j < 8; j++) {
            task->flags[j].b = task->flags[j].b | (j == child->e[i].a);
            Task_UpdatePriorityMask((Node *)task, j, task->flags[j].b);
        }
    }
}
