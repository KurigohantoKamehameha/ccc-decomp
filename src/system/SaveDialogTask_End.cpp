#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"

extern "C" {

void SaveDialogTask_End(void *p0Arg)
{
    SaveDialogTask *p0 = (SaveDialogTask *)p0Arg;
    int new_var;
    int new_var3;
    new_var3 = 0x1;
    new_var = 0x0 ^ 0;
    p0->locked = 0;
    Pad_SetEnabled((PadRepeat *)&g_Pad, new_var3, new_var);
}
}
