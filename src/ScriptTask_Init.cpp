#include "game/script.h"
#include "game/script_task_funcs.h"
#include "game/list_link_funcs.h"
#include "game/script_funcs.h"
#include "game/task_funcs.h"
#include "game/script_task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *ScriptTask_Init(ScriptTask *scriptTask)
{
    Task_Ctor((Task *)scriptTask, 0);
    (*(int **)((char *)scriptTask + 0x44)) = (int *)&ScriptTask_vtable;
    Script_Init((Script *)(((void *)((signed char *)scriptTask + 0x50))));
    ListLink_Init(((void *)((signed char *)scriptTask + 0x130)));
    (*(int *)((char *)scriptTask + 0x48)) = 0x100;
    return scriptTask;
}

#ifdef __cplusplus
}
#endif
