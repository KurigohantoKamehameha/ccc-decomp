#include "game/msg_dialog_task.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/pad_funcs.h"
#include "game/pad.h"
extern "C" {
typedef struct MsgDialogTask MsgDialogTask;

extern void MsgDialogTask_End(MsgDialogTask *msgDialogTask)
{
    MsgDialogTask *new_var3;
    int new_var2;
    char (*new_var)[1];
    unsigned char new_var4;
    new_var3 = msgDialogTask;
    new_var3->busy = 0;
    new_var4 = 0x1;
    new_var = (char (*)[1])&g_Pad;
    new_var2 = 0x0;
    Pad_SetEnabled((PadRepeat *)new_var, new_var4, new_var2);
}
}
