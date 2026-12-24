#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int DemoScene_vtable;

void *DemoScene_Ctor(void *arg0)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &DemoScene_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    (*(signed char *)((char *)arg0 + 0x4C)) = 0;
    Task_AddChild(g_RootTask, (int)(arg0));
    Task_SetPriority(arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
