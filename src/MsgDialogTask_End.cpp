#include "game/msg_dialog_task.h"
extern "C" {

typedef struct MsgDialogTask MsgDialogTask;

extern char g_Pad[1];
extern int Pad_SetEnabled(void *, int, int);

extern int MsgDialogTask_End(MsgDialogTask *p0)
{
    MsgDialogTask *new_var3;
    int new_var2;
    char (*new_var)[1];
    unsigned char new_var4;
    new_var3 = p0;
    new_var3->busy = 0;
    new_var4 = 0x1;
    new_var = &g_Pad;
    new_var2 = 0x0;
    int r0 = Pad_SetEnabled(new_var, new_var4, new_var2);
    return r0;
}
}
