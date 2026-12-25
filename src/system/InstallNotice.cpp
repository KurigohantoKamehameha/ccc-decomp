#include "game/install_notice.h"
#include "game/game_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/install_notice_globals.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/vec.h"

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

void InstallNotice_Dtor(InstallNotice *installNotice, int flag)
{
    if (installNotice) {
        installNotice->vtable = InstallNotice_vtable;
        installNotice->done = 1;
        Surface_Dtor(&installNotice->surface, 2);
        Task_Dtor((Task *)installNotice, 0);
        if (flag & 1)
            Mem_Free(installNotice);
    }
}

void InstallNotice_Create(void)
{
    void *result = 0;
    void *notice = Mem_New(0xA0);
    if (notice) {
        InstallNotice_Ctor(notice);
        result = notice;
    }
    g_InstallNotice = (InstallNotice *)result;
}

int InstallNotice_Get(void)
{
    return (int)g_InstallNotice;
}

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
}

void InstallNotice_Update(InstallNotice *installNotice)
{
    switch (installNotice->state) {
    case 0:
        break;
    case 1:
        installNotice->state = 2;
        break;
    case 2:
        if (Idle()) {
            Se_Play(SE_CONFIRM);
            installNotice->state = 3;
        }
        break;
    case 3:
        InstallNotice_Close(installNotice);
        break;
    }
}

void InstallNotice_Draw(char *notice)
{
    if (InstallNotice_IsOpen((InstallNotice *)notice))
        Surface_Draw((Surface *)(notice + 0x50));
}

void InstallNotice_Open(InstallNotice *installNotice, int skip)
{
    if (!skip)
        Surface_SetResource(&installNotice->surface, 0x1340059);
    installNotice->state = 1;
    Game_SetSuspended(1);
    Se_Play(SE_REFUSED);
}

int InstallNotice_IsOpen(InstallNotice *installNotice)
{
    int new_var;
    int result;
    result = 0;
    new_var = installNotice->state;
    switch (new_var) {
    case 0:
        new_var = result;
        return new_var;

    case 1:

    case 2:

    case 3:
        result = 1 ^ result;
        break;

    default:
        result = result;
    }

    return result;
}

void InstallNotice_Close(InstallNotice *installNotice)
{
    installNotice->state = 0;
    Game_SetSuspended(0);
}
