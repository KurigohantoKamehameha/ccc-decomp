#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void *PopupDialog_Ctor(void *);
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int FieldDialog_vtable;

void *FieldDialog_Ctor(void *arg0)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &FieldDialog_vtable;
    PopupDialog_Ctor(((void *)((signed char *)arg0 + 0x50)));
    Task_AddChild(g_RootTask, (int)(arg0));
    Task_SetPriority(arg0, 4);
    return arg0;
}

#ifdef __cplusplus
}
#endif
