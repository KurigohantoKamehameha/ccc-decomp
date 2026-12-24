#ifndef GAME_MSG_DIALOG_TASK_FUNCS_H
#define GAME_MSG_DIALOG_TASK_FUNCS_H

typedef struct MsgDialogTask MsgDialogTask;
typedef struct MsgParam MsgParam;

#ifdef __cplusplus
extern "C" {
#endif
MsgDialogTask *MsgDialogTask_Ctor(MsgDialogTask *msgDialogTask);
void MsgDialogTask_Draw(void);
void MsgDialogTask_Dtor(MsgDialogTask *msgDialogTask, int flag);
void MsgDialogTask_End(MsgDialogTask *msgDialogTask);
void MsgDialogTask_Request(MsgDialogTask *obj, MsgParam p);
int MsgDialogTask_ReturnFalse(void);
void MsgDialogTask_Start(MsgDialogTask *obj, MsgParam p);
void MsgDialogTask_Update(MsgDialogTask *msgDialogTask);
void MsgDialogTask_UpdateDialog(MsgDialogTask *msgDialogTask);
#ifdef __cplusplus
}
#endif

#endif
