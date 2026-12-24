#include "game/save.h"
#include "game/task_funcs.h"
#include "game/trigger_use_funcs.h"
#include "game/task_globals.h"
#include "game/trigger_use_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int TriggerUse_vtable;

void *TriggerUse_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &TriggerUse_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    TriggerUse_RequestPack((TriggerUse *)arg0);
    g_TriggerUse = (TriggerUse *)arg0;
    g_GameState.flags = (int)(g_GameState.flags | 0x100000);
    return arg0;
}

#ifdef __cplusplus
}
#endif
