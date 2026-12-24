#ifndef GAME_MSG_DIALOG_FUNCS_H
#define GAME_MSG_DIALOG_FUNCS_H

struct MsgDialog;

extern "C" {
void *MsgDialog_Ctor(void *arg0);
void MsgDialog_Dtor(MsgDialog *msgDialog, int f);
void MsgDialog_Finish(MsgDialog *msgDialog);
void MsgDialog_Update(MsgDialog *msgDialog);
}

#endif
