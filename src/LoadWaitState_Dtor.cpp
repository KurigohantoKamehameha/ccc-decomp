#include "game/heap_funcs.h"
#include "game/load_wait_funcs.h"
#include "game/load_wait_state_funcs.h"
#include "game/flow_state_globals.h"
#include "game/load_wait_state_globals.h"

extern "C" {

void LoadWaitState_Dtor(unsigned int *param_1, unsigned int param_2)
{
    unsigned int uVar1;

    if (param_1 != (unsigned int *)0x0) {
        *param_1 = (unsigned int)&LoadWaitState_vtable;
        LoadWait_Close();
        LoadWait_Destroy();
        *param_1 = (unsigned int)&FlowState_vtable;
        if ((param_2 & 1) != 0) {
            uVar1 = (unsigned int)Heap_Get(3);
            Heap_FreeOrFail((void *)uVar1, param_1);
        }
    }
    return;
}
}
