#include "game/load_wait_funcs.h"
#include "game/load_wait_state_funcs.h"
#include "game/load_wait_state_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int **LoadWaitState_Ctor(int **arg0)
{
    *arg0 = (int *)&LoadWaitState_vtable;
    if (LoadWait_Create((int *)&LoadWaitState_vtable) != 0) {
        LoadWait_Open();
    }
    return arg0;
}

#ifdef __cplusplus
}
#endif
