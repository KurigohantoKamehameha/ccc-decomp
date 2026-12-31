#ifndef GAME_SYSTEM_DIALOG_FUNCS_H
#define GAME_SYSTEM_DIALOG_FUNCS_H

#include "game/addr.h"

typedef struct SystemDialog SystemDialog;

#ifdef __cplusplus
extern "C" {
#endif
Addr SystemDialog_Ctor(SystemDialog *systemDialog);
void SystemDialog_Draw(void);
void SystemDialog_Dtor(SystemDialog *systemDialog, int flag);
int SystemDialog_IsBusy(SystemDialog *systemDialog);
int SystemDialog_ReturnFalse(void);
void SystemDialog_Update(void);
void SystemDialog_UpdateDialogs(SystemDialog *systemDialog);
#ifdef __cplusplus
}
#endif

#endif
