#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/poem_task_funcs.h"
#include "game/poem_task_state_funcs.h"
#include "game/task_funcs.h"
#include "game/poem_globals.h"
#include "game/poem_base_globals.h"
#include "game/poem_task_globals.h"
extern "C" {
extern char Poem_vtable[1], PoemTask_vtable[1];

typedef struct Iface {
    void *vt;
} Iface;

inline void Iface_Dtor(Iface *i)
{
    if (i)
        i->vt = D_08A2D498;
}

typedef struct T {
    char p0[0x44];
    void *vt;
    Iface i;
    int pad4C;
    Layout m50;
    char mB0[4];
} T;

void PoemTask_Dtor(void *s, unsigned int flags)
{
    if ((T *)s) {
        ((T *)s)->vt = PoemTask_vtable;
        ((T *)s)->i.vt = PoemTask_ifaceVtable;
        PoemTaskState_Dtor(((T *)s)->mB0, 2);
        Layout_Delete((Layout *)(int)(&((T *)s)->m50), 2);
        Iface_Dtor(&((T *)s)->i);
        Task_Dtor((Task *)((T *)s), 0);
        if (flags & 1)
            Mem_Free((T *)s);
    }
}
}
