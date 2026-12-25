#include "game/msg_dialog_task.h"
#include "game/pad_funcs.h"
#include "game/pad.h"

extern "C" {
typedef struct MsgParam {
    int f0[0xA7];
} MsgParam;

int MsgDialog_Start(void *, MsgParam);

void MsgDialogTask_Start(MsgDialogTask *task, MsgParam params)
{
    if (MsgDialog_Start(&task->dialog, params) != 0) {
        int z1 = 0;
        int z2 = 0;
        task->busy = 1;
        Pad_SetEnabled((PadRepeat *)&g_Pad, z1, z2);
    }
}
}
