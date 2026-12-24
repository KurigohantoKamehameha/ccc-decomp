#include "game/title_state_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int TitleState_vtable;

int **TitleState_Ctor(int **arg0)
{
    *arg0 = &TitleState_vtable;
    return arg0;
}

#ifdef __cplusplus
}
#endif
