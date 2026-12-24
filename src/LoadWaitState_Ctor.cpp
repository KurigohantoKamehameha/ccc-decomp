#include "game/load_wait_funcs.h"
#include "game/load_wait_state_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int LoadWaitState_vtable;

int **LoadWaitState_Ctor(int **arg0)
{
    *arg0 = &LoadWaitState_vtable;
    if (LoadWait_Create(&LoadWaitState_vtable) != 0) {
        LoadWait_Open();
    }
    return arg0;
}

#ifdef __cplusplus
}
#endif
