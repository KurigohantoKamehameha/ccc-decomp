#ifndef GAME_SYSTEM_DIALOG_FUNCS_H
#define GAME_SYSTEM_DIALOG_FUNCS_H

struct SystemDialog;

extern "C" {
void SystemDialog_Draw(void);
void SystemDialog_Dtor(SystemDialog *systemDialog, int f);
int SystemDialog_IsBusy(SystemDialog *systemDialog);
int SystemDialog_ReturnFalse(void);
void SystemDialog_Update(void);
void SystemDialog_UpdateDialogs(SystemDialog *systemDialog);
}

#endif
