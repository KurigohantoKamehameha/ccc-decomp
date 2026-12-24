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

extern int g_PoemCurrent;
extern void Poem_Unload(void *);
extern void Event_ClearCurrentBusy(void);
extern void FadeRect_Dtor(void *, int);

typedef struct S {
    char p0[0x44];
    void *vt;
    Iface i;
    int pad4C;
    Layout m50;
    Layout mB0;
    char m110[4];
} S;

void Poem_Dtor(void *s, unsigned int flags)
{
    if ((S *)s) {
        ((S *)s)->vt = Poem_vtable;
        ((S *)s)->i.vt = Poem_ifaceVtable;
        Poem_Unload((S *)s);
        g_PoemCurrent = 0;
        Event_ClearCurrentBusy();
        FadeRect_Dtor(((S *)s)->m110, 2);
        Layout_Delete((int)(&((S *)s)->mB0), 2);
        Layout_Delete((int)(&((S *)s)->m50), 2);
        Iface_Dtor(&((S *)s)->i);
        Task_Dtor((S *)s, 0);
        if (flags & 1)
            Mem_Free((S *)s);
    }
}
}
