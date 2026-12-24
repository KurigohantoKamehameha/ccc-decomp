#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_AreaRoute;
extern int g_TaskList;
extern int AreaRoute_vtable;

void *AreaRoute_Ctor(void *arg0)
{
    List_Init(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &AreaRoute_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    List_PushBack(g_TaskList, (int)(arg0));
    AreaRoute_RequestPack(arg0);
    g_AreaRoute = arg0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
