#ifndef GAME_MSG_DIALOG_TASK_FUNCS_H
#define GAME_MSG_DIALOG_TASK_FUNCS_H

struct MsgDialogTask;

extern "C" {
MsgDialogTask *MsgDialogTask_Ctor(MsgDialogTask *msgDialogTask);
void MsgDialogTask_Draw(void);
void MsgDialogTask_Dtor(MsgDialogTask *msgDialogTask, int flag);
void MsgDialogTask_End(MsgDialogTask *msgDialogTask);
int MsgDialogTask_ReturnFalse(void);
void MsgDialogTask_Update(MsgDialogTask *msgDialogTask);
void MsgDialogTask_UpdateDialog(MsgDialogTask *msgDialogTask);
}

#endif
