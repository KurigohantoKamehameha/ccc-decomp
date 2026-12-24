#include "game/hunting_get_funcs.h"
#include "game/task_funcs.h"
#include "game/hunting_get_globals.h"
#include "game/task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int HuntingGet_vtable;

void *HuntingGet_Ctor(void *arg0, int arg1)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &HuntingGet_vtable;
    (*(int *)((char *)arg0 + 0x4C)) = 0;
    (*(int *)((char *)arg0 + 0x50)) = arg1;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    HuntingGet_RequestPack((HuntingGet *)arg0);
    g_HuntingGet = (HuntingGet *)arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
