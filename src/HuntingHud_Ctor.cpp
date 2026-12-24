#include "game/hunting_hud_funcs.h"
#include "game/task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int HuntingHud_vtable;

void *HuntingHud_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &HuntingHud_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
