#include "game/layout.h"
#include "game/area_title_funcs.h"
#include "game/libc_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/area_title_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *AreaTitle_Ctor(void *arg0, int arg1)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&AreaTitle_vtable;
    Layout_Init((Layout *)(void *)((signed char *)arg0 + 0x50));
    (*(int *)((char *)arg0 + 0xB0)) = 0;
    (*(int *)((char *)arg0 + 0xB4)) = arg1;
    memset(((void *)((signed char *)arg0 + 0xB8)), 0, 0x40);
    Task_AddChild((Task *)g_RootTask, (Task *)arg0);
    Task_SetPriority((Task *)arg0, 7);
    return arg0;
}

#ifdef __cplusplus
}
#endif
