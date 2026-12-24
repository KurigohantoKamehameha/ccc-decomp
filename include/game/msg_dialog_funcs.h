#ifndef GAME_MSG_DIALOG_FUNCS_H
#define GAME_MSG_DIALOG_FUNCS_H

typedef struct MsgDialog MsgDialog;
typedef struct Params Params;

#ifdef __cplusplus
extern "C" {
#endif
void *MsgDialog_Ctor(void *arg0);
void MsgDialog_Dtor(MsgDialog *msgDialog, int f);
void MsgDialog_Finish(MsgDialog *msgDialog);
int MsgDialog_Start(MsgDialog *msgDialog, Params p);
void MsgDialog_Update(MsgDialog *msgDialog);
#ifdef __cplusplus
}
#endif

#endif
