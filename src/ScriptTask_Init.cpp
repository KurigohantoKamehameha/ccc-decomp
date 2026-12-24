#include "game/funcs.h"
#include "game/script.h"

#ifdef __cplusplus
extern "C" {
#endif
void *ListLink_Init(void *);
extern int ScriptTask_vtable;

void *ScriptTask_Init(void *arg0)
{
    Task_Ctor(arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &ScriptTask_vtable;
    Script_Init((Script *)(((void *)((signed char *)arg0 + 0x50))));
    ListLink_Init(((void *)((signed char *)arg0 + 0x130)));
    (*(int *)((char *)arg0 + 0x48)) = 0x100;
    return arg0;
}

#ifdef __cplusplus
}
#endif
