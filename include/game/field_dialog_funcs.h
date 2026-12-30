#ifndef GAME_FIELD_DIALOG_FUNCS_H
#define GAME_FIELD_DIALOG_FUNCS_H

#include "game/bool.h"

typedef struct FieldDialog FieldDialog;

#ifdef __cplusplus
extern "C" {
#endif
void *FieldDialog_Ctor(FieldDialog *fieldDialog);
void FieldDialog_Destroy(void);
void FieldDialog_DestroyTrap(void);
void FieldDialog_Draw(FieldDialog *fieldDialog);
void FieldDialog_Dtor(FieldDialog *fieldDialog, int flag);
FieldDialog *FieldDialog_Get(void);
int FieldDialog_IsYes(FieldDialog *fieldDialog);
void FieldDialog_Open(FieldDialog *fieldDialog, int text, int noPause, int mode);
void FieldDialog_OpenItem(FieldDialog *dialog, int text, int noPause, int mode);
void FieldDialog_OpenMode3(FieldDialog *dialog, int text);
void FieldDialog_OpenMode4(FieldDialog *dialog, int text);
void FieldDialog_OpenMode5(FieldDialog *dialog, int text1, int text2);
void FieldDialog_OpenMode6(FieldDialog *dialog, int text1, int text2);
void FieldDialog_SetText(FieldDialog *fieldDialog, int text, int index);
void FieldDialog_Update(FieldDialog *fieldDialog);
#ifdef __cplusplus
bool FieldDialog_Create(void);
}
#endif

#endif
