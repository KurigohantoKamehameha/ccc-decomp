#include "game/system_dialog.h"
#include "game/msg_dialog_task_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/system_dialog_funcs.h"

void SystemDialog_UpdateDialogs(SystemDialog *systemDialog)
{
    SaveDialogTask_UpdateDialog(systemDialog->saveDialog);
    MsgDialogTask_UpdateDialog((MsgDialogTask *)systemDialog->msgDialog);
}
