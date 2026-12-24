#include "game/stl.h"
struct Task;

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

extern "C" void *Task_vtable;
extern "C" int D_08A29A4C;
extern "C" void Task_DeleteChildren(Task *);
extern "C" void TaskList_Clear(List<int> *);

extern "C" void Task_Dtor(Task *o, int flags)
{
    if (o) {
        o->vt = &Task_vtable;
        D_08A29A4C++;
        Task_DeleteChildren(o);
        if (o->parent) {
            List<Task *>::iterator it;
            it = o->parent->l.begin();
            while (it != o->parent->l.end()) {
                if (*it == o) {
                    o->parent->l.erase(it);
                    break;
                }
                ++it;
            }
        }
        D_08A29A4C--;
        o->magic = 0;
        if (&o->l) {
            TaskList_Clear(&o->l);
            if (o->l.head)
                Mem_Free(o->l.head);
        }
        if (flags & 1)
            Mem_Free(o);
    }
}
