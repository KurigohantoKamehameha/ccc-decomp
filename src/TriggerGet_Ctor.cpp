#include "game/task_funcs.h"
#include "game/trigger_get_funcs.h"
#include "game/task_globals.h"
#include "game/trigger_get_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int TriggerGet_vtable;

void *TriggerGet_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &TriggerGet_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    TriggerGet_RequestPack((TriggerGet *)arg0);
    g_TriggerGet = (TriggerGet *)arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
