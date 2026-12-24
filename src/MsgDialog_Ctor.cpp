#include "game/msg_dialog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int MsgDialog_vtable;

void *MsgDialog_Ctor(void *arg0)
{
    (*(int **)((char *)arg0 + 0x2C8)) = &MsgDialog_vtable;
    (*(signed char *)((char *)arg0 + 0)) = 0;
    (*(signed char *)((char *)arg0 + 1)) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
