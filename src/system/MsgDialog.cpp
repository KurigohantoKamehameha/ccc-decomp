#include "game/addr.h"
#include "game/msg_dialog.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/msg_dialog_funcs.h"
#include "game/msg_dialog_globals.h"
#include "game/save_data_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/utility_status.h"

extern "C" {
int sceUtilityMsgDialogGetStatus(void);
int sceUtilityMsgDialogShutdownStart(void);
extern int sceUtilityMsgDialogUpdate(int, int);
int sceUtilityMsgDialogInitStart(void *params);
}

void *MsgDialog_Ctor(void *msgDialog)
{
    ((MsgDialog *)msgDialog)->vtable = &MsgDialog_vtable;
    ((MsgDialog *)msgDialog)->active = 0;
    ((MsgDialog *)msgDialog)->finished = 0;
    return msgDialog;
}

void MsgDialog_Dtor(MsgDialog *msgDialog, int flag)
{
    if (msgDialog) {
        msgDialog->vtable = MsgDialog_vtable;
        if (flag & 1)
            Mem_Free(msgDialog);
    }
}

void MsgDialog_Finish(MsgDialog *msgDialog)
{
    if (!msgDialog->active)
        return;
    switch (sceUtilityMsgDialogGetStatus()) {
    case UTILITY_STARTING:
        break;
    case UTILITY_RUNNING:
        msgDialog->finished = 1;
        break;
    case UTILITY_QUIT:
        msgDialog->finished = 0;
        sceUtilityMsgDialogShutdownStart();
        break;
    case UTILITY_FINISHED:
        break;
    case UTILITY_NONE:
        msgDialog->active = 0;
        break;
    }
}

void MsgDialog_Update(MsgDialog *msgDialog)
{
    if (msgDialog->active == 0) {
        return;
    }
    if (msgDialog->finished == 0) {
        return;
    }
    sceUtilityMsgDialogUpdate(0x2, msgDialog->active);
}

void MsgDialog_SetupParams(MsgDialog *unused, MsgDialogParam *param, MsgDialogInfo info)
{
    int size = sizeof(MsgDialogParam);
    memset(param, 0, sizeof(MsgDialogParam));
    SaveData_SetSystemParams((Addr)g_SystemDialog, (Param *)param);
    param->size = size;
    if (info.hasMessage == 0) {
        param->mode = MSG_DIALOG_ERROR;
        param->err = info.error;
    } else {
        param->mode = MSG_DIALOG_TEXT;
        strcpy(param->msg, info.message);
        // Tests the cleared copy instead of info, so these two texts are never set.
        if (param->left[0])
            strcpy(param->left, info.left);
        if (param->right[0])
            strcpy(param->right, info.right);
    }
    int isNormal = info.isNormal;
    MsgDialogParam *paramPtr = param;
    int flags = paramPtr->flags;
    unsigned char hasSound = info.hasSound;
    int buttonType = info.buttonType;
    unsigned char canCancel = info.canCancel;
    int defaultButton = info.defaultButton;
    if (isNormal) {
        flags |= MSG_DIALOG_NORMAL;
        paramPtr->flags = flags;
    }
    if (!hasSound) {
        flags |= MSG_DIALOG_NO_SOUND;
        paramPtr->flags = flags;
    }
    if (buttonType) {
        if (buttonType == MSG_BUTTONS_YES_NO)
            flags |= MSG_DIALOG_YES_NO;
        else
            flags |= MSG_DIALOG_OK;
        paramPtr->flags = flags;
    }
    if (!canCancel) {
        flags |= MSG_DIALOG_NO_CANCEL;
        paramPtr->flags = flags;
    }
    if (defaultButton == 0) {
    } else if (defaultButton == 1) {
    } else if (defaultButton == 2) {
        flags |= MSG_DIALOG_DEFAULT_NO;
        paramPtr->flags = flags;
    }
}

int MsgDialog_Start(MsgDialog *msgDialog, MsgDialogInfo params)
{
    msgDialog->pressedButton = 0;
    if (msgDialog->active)
        return 0;
    MsgDialog_SetupParams(msgDialog, (MsgDialogParam *)msgDialog->params, params);
    if (sceUtilityMsgDialogInitStart(msgDialog->params) != 0)
        return 0;
    {
        int active = 1;
        msgDialog->active = active;
        return active;
    }
}
