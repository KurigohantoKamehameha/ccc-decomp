#include "game/vec.h"
#include "game/install_notice_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/install_notice_globals.h"

extern "C" {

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
    Task_Ctor((Task *)o, 0);
    o->vt = InstallNotice_vtable;
    Surface_Ctor((Surface *)&o->surface);
    Task_AddChild((Task *)g_RootTask, (Task *)o);
    Task_SetPriority((Task *)o, 7);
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
