#include "game/hunting_hud_funcs.h"
#include "game/task_funcs.h"
#include "game/hunting_hud_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *HuntingHud_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&HuntingHud_vtable;
    (*(int *)((char *)arg0 + 0x48)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
