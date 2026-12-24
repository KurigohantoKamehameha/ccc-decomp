#include "game/msg_dialog.h"

extern "C" {
int sceUtilityMsgDialogGetStatus(void);
int sceUtilityMsgDialogShutdownStart(void);

void MsgDialog_Finish(struct MsgDialog *d)
{
    if (!d->active)
        return;
    switch (sceUtilityMsgDialogGetStatus()) {
    case 1:
        break;
    case 2:
        d->finished = 1;
        break;
    case 3:
        d->finished = 0;
        sceUtilityMsgDialogShutdownStart();
        break;
    case 4:
        break;
    case 0:
        d->active = 0;
        break;
    }
}
}
