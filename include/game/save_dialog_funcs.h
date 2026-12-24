#ifndef GAME_SAVE_DIALOG_FUNCS_H
#define GAME_SAVE_DIALOG_FUNCS_H

struct Param;
struct SaveDialog;

extern "C" {
SaveDialog *SaveDialog_Ctor(SaveDialog *saveDialog);
void SaveDialog_Dtor(SaveDialog *self, int flags);
void SaveDialog_Finish(SaveDialog *saveDialog);
void SaveDialog_FreeIcons(SaveDialog *saveDialog);
int SaveDialog_GetResult(SaveDialog *saveDialog, bool raw);
void SaveDialog_SetupDelete(SaveDialog *saveDialog, void *p1Arg);
void SaveDialog_SetupLoad(SaveDialog *saveDialog, void *p1Arg);
void SaveDialog_SetupSave(SaveDialog *saveDialog, Param *p);
int SaveDialog_Start(SaveDialog *saveDialog, int mode);
int SaveDialog_Update(void);
}

#endif
