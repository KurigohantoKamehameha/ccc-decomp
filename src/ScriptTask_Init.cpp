#include "game/funcs.h"
#include "game/script.h"
struct ScriptTask;

#ifdef __cplusplus
extern "C" {
#endif
void *ListLink_Init(void *);
extern int ScriptTask_vtable;

void *ScriptTask_Init(ScriptTask *scriptTask)
{
    Task_Ctor(scriptTask, 0);
    (*(int **)((char *)scriptTask + 0x44)) = &ScriptTask_vtable;
    Script_Init((Script *)(((void *)((signed char *)scriptTask + 0x50))));
    ListLink_Init(((void *)((signed char *)scriptTask + 0x130)));
    (*(int *)((char *)scriptTask + 0x48)) = 0x100;
    return scriptTask;
}

#ifdef __cplusplus
}
#endif
