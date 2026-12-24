#include "game/system_dialog.h"

extern "C" int SaveDialogTask_UpdateDialog(int);
extern "C" int MsgDialogTask_UpdateDialog(int);

extern "C" int SystemDialog_UpdateDialogs(SystemDialog *p0)
{
    SaveDialogTask_UpdateDialog(((int)p0->saveDialog));
    int r1 = MsgDialogTask_UpdateDialog(((int)p0->msgDialog));
    return r1;
}
