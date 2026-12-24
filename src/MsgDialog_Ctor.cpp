#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *MsgDialog_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 0x2C8)) = (int *)&MsgDialog_vtable;
    (*(signed char *)((char *)arg0 + 0)) = 0;
    (*(signed char *)((char *)arg0 + 1)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
