#include "game/funcs.h"
#include "game/load_wait_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int LoadWait_vtable;

void *LoadWait_Ctor(LoadWait *loadWait)
{
    Task_Ctor(loadWait, 0);
    (*(int **)((char *)loadWait + 0x44)) = &LoadWait_vtable;
    Task_AddChild(g_RootTask, (int)(loadWait));
    Task_SetPriority(loadWait, 7);
    return loadWait;
}

#ifdef __cplusplus
}
#endif
