#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int TitleScene_vtable;

void *TitleScene_Ctor(void *arg0)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &TitleScene_vtable;
    (*(int *)((char *)arg0 + 0x48)) = -1;
    Task_AddChild(g_RootTask, (int)(arg0));
    Task_SetPriority(arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
