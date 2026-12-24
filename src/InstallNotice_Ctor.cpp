#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/install_notice_funcs.h"

extern "C" {
void Task_SetPriority(void *, int);
extern void *g_RootTask;
extern char InstallNotice_vtable[1];

typedef struct O {
    char pad[0x44];
    void *vt;
    char p48[8];
    Vec2W surface;
    char p60[0x10];

    union {
        int color;

        struct {
            int id;
        } k;
    };

    int layer, priority;
    char p7C[0xC];
    int enabled;
} O;

void *InstallNotice_Ctor(void *oArg)
{
    O *o = (O *)oArg;
    Vec2W t;
    Task_Ctor(o, 0);
    o->vt = InstallNotice_vtable;
    Surface_Ctor(&o->surface);
    Task_AddChild((int)g_RootTask, (int)o);
    Task_SetPriority(o, 7);
    t.x = 0.0f;
    t.y = 0.0f;
    o->surface = t;
    o->k.id = -1;
    o->color = -1;
    o->layer = 3;
    o->priority = 13;
    o->enabled = 1;
    return o;
}
}
