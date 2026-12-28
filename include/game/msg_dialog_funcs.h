#ifndef GAME_MSG_DIALOG_FUNCS_H
#define GAME_MSG_DIALOG_FUNCS_H

typedef struct MsgDialog MsgDialog;
typedef struct MsgDialogInfo MsgDialogInfo;
typedef struct MsgDialogParam MsgDialogParam;

#ifdef __cplusplus
extern "C" {
#endif
void *MsgDialog_Ctor(void *msgDialog);
void MsgDialog_Dtor(MsgDialog *msgDialog, int flag);
void MsgDialog_Finish(MsgDialog *msgDialog);
void MsgDialog_SetupParams(MsgDialog *unused, MsgDialogParam *param, MsgDialogInfo info);
int MsgDialog_Start(MsgDialog *msgDialog, MsgDialogInfo params);
void MsgDialog_Update(MsgDialog *msgDialog);
#ifdef __cplusplus
}
#endif

#endif
