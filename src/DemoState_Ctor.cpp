#include "game/demo_state_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int DemoState_vtable;

int **DemoState_Ctor(int **arg0)
{
    *arg0 = &DemoState_vtable;
    return arg0;
}

#ifdef __cplusplus
}
#endif
