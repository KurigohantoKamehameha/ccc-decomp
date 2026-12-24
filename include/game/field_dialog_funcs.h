#ifndef GAME_FIELD_DIALOG_FUNCS_H
#define GAME_FIELD_DIALOG_FUNCS_H

typedef struct FieldDialog FieldDialog;

#ifdef __cplusplus
extern "C" {
#endif
void *FieldDialog_Ctor(FieldDialog *fieldDialog);
void FieldDialog_Destroy(int arg0, int arg1, int arg2, int arg3);
void FieldDialog_DestroyTrap(void);
void FieldDialog_Draw(FieldDialog *fieldDialog);
void FieldDialog_Dtor(FieldDialog *fieldDialog, int flag);
int FieldDialog_Get(int arg0, int arg1, int arg2, int arg3);
int FieldDialog_IsYes(FieldDialog *fieldDialog);
int FieldDialog_Open(FieldDialog *fieldDialog, int p1, int p2, int p3);
void FieldDialog_OpenItem(void *arg0, int arg1, int arg2, int arg3);
int FieldDialog_OpenMode3(int p0, int p1);
int FieldDialog_OpenMode4(int p0, int p1);
int FieldDialog_OpenMode5(int p0, int p1, int p2);
int FieldDialog_OpenMode6(int p0, int p1, int p2);
void FieldDialog_SetText(FieldDialog *fieldDialog, int arg1, int arg2);
void FieldDialog_Update(FieldDialog *fieldDialog);
#ifdef __cplusplus
bool FieldDialog_Create(int arg0, int arg1, int arg2, int arg3);
}
#endif

#endif
