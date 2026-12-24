#include "game/task_funcs.h"

struct N {
    struct N *next;
    int a;
    int v;
};

struct H {
    struct N *first;
};

struct L {
    int x;
    struct H *h;
};

struct It {
    struct N *p;

    It(struct N *q) : p(q) {}

    void inc() { p = p->next; }
};

int Task_GetChild(void *lArg, int n)
{
    L *l = (L *)lArg;
    It it(l->h->first);
    for (int i = 0; i < n; i++)
        it.inc();
    return it.p->v;
}
