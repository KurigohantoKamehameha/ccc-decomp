#include "game/beginning_funcs.h"
#include "game/task_funcs.h"
#include "game/beginning_globals.h"
#include "game/task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int Beginning_vtable;

void *Beginning_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &Beginning_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    Beginning_RequestPack((Beginning *)arg0);
    g_Beginning = (Beginning *)arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
