#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_TriggerGet;
extern int g_RootTask;
extern int TriggerGet_vtable;

void *TriggerGet_Ctor(void *arg0)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &TriggerGet_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild(g_RootTask, (int)(arg0));
    TriggerGet_RequestPack(arg0);
    g_TriggerGet = arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
