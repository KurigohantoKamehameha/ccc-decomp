#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/event_model_globals.h"
#include "game/if_model_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

int EventModel_Ctor(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5)
{
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&EventModel_vtable;
    *(unsigned int *)(param_1 + 0x48) = 0;
    *(unsigned int *)(param_1 + 0x4c) = 0;
    *(unsigned int *)(param_1 + 0x50) = param_2;
    *(unsigned int *)(param_1 + 0x54) = param_3;
    *(unsigned int *)(param_1 + 0x58) = param_4;
    *(unsigned int *)(param_1 + 0x68) = param_5;
    memset((unsigned int *)(param_1 + 0x6c), 0, 0xff);
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    return param_1;
}

void EventModel_Dtor(EventModel *eventModel, int f)
{
    if (eventModel) {
        eventModel->vtable = (void *)EventModel_vtable;
        EventModel_ReleasePak(eventModel);
        Task_Dtor((Task *)eventModel, 0);
        if (f & 1)
            Mem_Free(eventModel);
    }
}

void EventModel_Update(EventModel *eventModel)
{
    switch (eventModel->state) {
    case 0:
        break;
    case 1:
        EventModel_RequestPak(eventModel);
        eventModel->state = 2;
        break;
    case 2:
        if (EventModel_IsPakReady(eventModel))
            eventModel->state = 0;
        break;
    case 3:
        Mob_Update(((Mob *)eventModel->obj));
        Mob_UpdateParts((MobLayout *)(int)(((Mob *)eventModel->obj)->layout), 0, 0, 0);
        break;
    case 4:
        EventModel_FreePak(eventModel);
        break;
    }
}

struct B {
    int x;
    void *p;
};

void EventModel_Draw(EventModel *eventModel)
{
    if (eventModel->state == 3)
        Mob_Draw((Script *)(((struct B *)eventModel->obj)->p), 0.0f, 0.0f, 0);
}

void EventModel_SetPath(void *arg0, int arg1)
{
    memcpy((void *)(int)(void *)((signed char *)arg0 + 0x6C), (const void *)arg1, strlen((const char *)arg1));
    (*(int *)((char *)arg0 + 0x4C)) = 1;
}

int EventModel_Play(EventModel *eventModel)
{
    IfModel_LoadAssets2(eventModel);
    int r1 = Mob_Play((Mob *)eventModel->obj, -1, 0, 0);
    eventModel->state = 0x3;
    return r1;
}

struct S2;

struct S2 {
    int flags;
};

int EventModel_IsDone(EventModel *eventModel)
{
    if (eventModel->state != 0x3) {
        return 0;
    }
    if ((((S2 *)eventModel->obj)->flags & 0x2) == 0) {
        return 0;
    }
    return 0x1;
}

void EventModel_Release(EventModel *eventModel)
{
    LayoutRes_Unload(eventModel->layoutRes);
    TexBank_Free(eventModel->texBank);
    ResTable_Remove(eventModel->resTable);
    if (((int)eventModel->obj) == 0) {
        return;
    }
    Mob_Delete((Mob *)eventModel->obj);
    return;
}

void EventModel_ReleasePak(EventModel *eventModel)
{
    EventModel_FreePak(eventModel);
    eventModel->done = 0x1;
}

void EventModel_RequestPak(EventModel *eventModel)
{
    int param_1 = (int)eventModel;
    unsigned char auStack_110[256];

    memset((unsigned int *)auStack_110, 0, 0xff);
    Path_StripExt((const char *)(void *)(param_1 + 0x6c), (char *)auStack_110);
    Pak_Request((char *)auStack_110, 0, 0xffffffff, 0, 0);
    return;
}

int EventModel_IsPakReady(EventModel *eventModel)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void EventModel_FreePak(EventModel *eventModel)
{
    int p0 = (int)eventModel;
    Pak_ReleaseByName((p0 + 108));
    Pak_Release((p0 + 108));
}
