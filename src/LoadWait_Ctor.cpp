#include "game/load_wait_funcs.h"
#include "game/task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_RootTask;
extern int LoadWait_vtable;

void *LoadWait_Ctor(LoadWait *loadWait)
{
    Task_Ctor((Task *)loadWait, 0);
    (*(int **)((char *)loadWait + 0x44)) = &LoadWait_vtable;
    Task_AddChild((Task *)g_RootTask, (Task *)loadWait);
    Task_SetPriority((Task *)loadWait, 7);
    return loadWait;
}

#ifdef __cplusplus
}
#endif
