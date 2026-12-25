#include "game/stl.h"

struct E {
    unsigned char active, enabled;
    int priority;
};

struct B2 {
    unsigned char enabled, used;
};

struct Task {
    int a;
    List<Task *> l;
    List<Task *>::iterator i1, i2;
    int parent;
    B2 flags[8];
    E e[2];
    unsigned char done, updated;
    char p36[0xE];
    virtual ~Task();
    virtual void v1();
    virtual void v2();
    virtual void v3(int);
    virtual void v4(int);
};

extern "C" void Task_SendEvent(Task *task, int n)
{
    task->v3(n);
    if (task->l.size()) {
        List<Task *>::iterator &cur = task->i2;
        cur = task->l.begin();
        while (cur != task->l.end()) {
            List<Task *>::iterator it = cur;
            (*cur)->v4(n);
            if (!task->l.size())
                break;
            if (cur == task->l.end())
                break;
            if (cur == it)
                ++cur;
        }
        cur = task->l.end();
    }
}
