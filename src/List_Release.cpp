#include "game/stl.h"
struct Task;
struct Reg { int f0; List<Task *> l; };
struct Task { int f0; List<int> l; char p8[8]; Reg *reg; char p14[0x44 - 0x14]; void *vt; };
extern "C" void *D_08A2D068;
extern "C" int D_08A29A4C;
extern "C" void Task_DeleteChildren(Task *);
extern "C" void TaskList_Clear(List<int> *);
extern "C" void List_Release(Task *o, int flags)
{
    if (o) {
        o->vt = &D_08A2D068;
        D_08A29A4C++;
        Task_DeleteChildren(o);
        if (o->reg) {
            List<Task *>::iterator it;
            it = o->reg->l.begin();
            while (it != o->reg->l.end()) {
                if (*it == o) {
                    o->reg->l.erase(it);
                    break;
                }
                ++it;
            }
        }
        D_08A29A4C--;
        o->f0 = 0;
        if (&o->l) {
            TaskList_Clear(&o->l);
            if (o->l.head)
                Mem_Free(o->l.head);
        }
        if (flags & 1)
            Mem_Free(o);
    }
}
