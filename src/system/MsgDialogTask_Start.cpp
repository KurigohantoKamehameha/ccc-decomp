#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_task.h"
#include "game/pad.h"
#include "game/pad_funcs.h"

extern "C" {
void MsgDialogTask_Start(MsgDialogTask *task, MsgDialogInfo params)
{
    if (MsgDialog_Start(&task->dialog, params) != 0) {
        int z1 = 0;
        int z2 = 0;
        task->busy = 1;
        Pad_SetEnabled((PadRepeat *)&g_Pad, z1, z2);
    }
}
}
