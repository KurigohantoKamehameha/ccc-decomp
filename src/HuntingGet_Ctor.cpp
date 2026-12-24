#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void HuntingGet_RequestPack(void *);
extern void *g_HuntingGet;
extern int g_RootTask;
extern int HuntingGet_vtable;

void *HuntingGet_Ctor(void *arg0, int arg1)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &HuntingGet_vtable;
    (*(int *)((char *)arg0 + 0x4C)) = 0;
    (*(int *)((char *)arg0 + 0x50)) = arg1;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    Task_AddChild(g_RootTask, (int)(arg0));
    HuntingGet_RequestPack(arg0);
    g_HuntingGet = arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
