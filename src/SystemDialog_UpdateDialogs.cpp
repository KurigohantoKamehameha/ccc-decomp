#include "game/system_dialog.h"

extern "C" int SaveDialogTask_UpdateDialog(int);
extern "C" int MsgDialogTask_UpdateDialog(int);

extern "C" void SystemDialog_UpdateDialogs(SystemDialog *systemDialog)
{
    SaveDialogTask_UpdateDialog(((int)systemDialog->saveDialog));
    MsgDialogTask_UpdateDialog(((int)systemDialog->msgDialog));
}
