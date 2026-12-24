#include "game/stl.h"

struct Obj {
    char p[0x44];
    virtual void v0(int);
};

struct Task {
    int a;
    List<Obj *> l;
    char p[0xD];
    unsigned char used[16];
};

extern "C" void Task_DeleteChildren(Task *task)
{
    int i;
    while (task->l.size()) {
        List<Obj *>::iterator it = task->l.end();
        --it;
        if (*it)
            (*it)->v0(3);
    }
    for (i = 0; i < 8; i++)
        task->used[i * 2] = 0;
}
