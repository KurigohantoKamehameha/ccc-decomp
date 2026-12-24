#include "game/field_state_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int FieldState_vtable;

void *FieldState_Ctor(void *arg0, int arg1)
{
    (*(int **)((char *)arg0 + 0)) = &FieldState_vtable;
    (*(signed char *)((char *)arg0 + 4)) = (signed char)(arg1 & 0xFF);
    return arg0;
}

#ifdef __cplusplus
}
#endif
