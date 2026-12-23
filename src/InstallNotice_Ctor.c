#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

void Task_SetPriority(void *, int);
extern void *g_TaskList;
extern char InstallNotice_vtable[1];
typedef struct O { char pad[0x44]; void *vt; char p48[8]; Vec2W v50; char p60[0x10]; union { int f70; struct { int id; } k; }; int f74, f78; char p7C[0xC]; int f88; } O;
O *InstallNotice_Ctor(O *o)
{
    Vec2W t;
    List_Init(o, 0);
    o->vt = InstallNotice_vtable;
    Surface_Ctor(&o->v50);
    List_PushBack(g_TaskList, o);
    Task_SetPriority(o, 7);
    t.x = 0.0f;
    t.y = 0.0f;
    o->v50 = t;
    o->k.id = -1;
    o->f70 = -1;
    o->f74 = 3;
    o->f78 = 13;
    o->f88 = 1;
    return o;
}
