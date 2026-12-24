#include "game/layout.h"
#include "game/event_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/poem_funcs.h"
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
        Layout_Delete((Layout *)(int)(&((S *)s)->mB0), 2);
        Layout_Delete((Layout *)(int)(&((S *)s)->m50), 2);
        Iface_Dtor(&((S *)s)->i);
        Task_Dtor((Task *)((S *)s), 0);
        if (flags & 1)
            Mem_Free((S *)s);
    }
}
}
