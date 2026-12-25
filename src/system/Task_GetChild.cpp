#include "game/task_funcs.h"

struct N {
    struct N *next;
    int a;
    int v;
};

struct H {
    struct N *first;
};

struct Task {
    int x;
    struct H *h;
};

struct It {
    struct N *p;

    It(struct N *q) : p(q) {}

    void inc() { p = p->next; }
};

int Task_GetChild(Task *task, int index)
{
    It iter(task->h->first);
    for (int i = 0; i < index; i++)
        iter.inc();
    return iter.p->v;
}
