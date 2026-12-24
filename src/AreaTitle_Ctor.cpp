#include "game/funcs.h"
#include "game/layout.h"
#include "game/area_title_funcs.h"
#include "game/libc_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *Layout_Init(void *);
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int AreaTitle_vtable;

void *AreaTitle_Ctor(void *arg0, int arg1)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &AreaTitle_vtable;
    Layout_Init(((void *)((signed char *)arg0 + 0x50)));
    (*(int *)((char *)arg0 + 0xB0)) = 0;
    (*(int *)((char *)arg0 + 0xB4)) = arg1;
    memset(((void *)((signed char *)arg0 + 0xB8)), 0, 0x40);
    Task_AddChild(g_RootTask, (int)(arg0));
    Task_SetPriority(arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
