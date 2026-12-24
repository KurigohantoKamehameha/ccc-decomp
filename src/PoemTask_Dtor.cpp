#include "game/funcs.h"
#include "game/layout.h"
extern "C" {
extern char Poem_vtable[1], Poem_ifaceVtable[1], D_08A2D498[1], PoemTask_vtable[1], PoemTask_ifaceVtable[1];

typedef struct Iface {
    void *vt;
} Iface;

inline void Iface_Dtor(Iface *i)
{
    if (i)
        i->vt = D_08A2D498;
}

extern void PoemTaskState_Dtor(void *, int);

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
        Layout_Delete((int)(&((T *)s)->m50), 2);
        Iface_Dtor(&((T *)s)->i);
        Task_Dtor((T *)s, 0);
        if (flags & 1)
            Mem_Free((T *)s);
    }
}
}
