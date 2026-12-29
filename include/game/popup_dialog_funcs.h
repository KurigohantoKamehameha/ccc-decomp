#ifndef GAME_POPUP_DIALOG_FUNCS_H
#define GAME_POPUP_DIALOG_FUNCS_H

typedef struct PopupDialog PopupDialog;
typedef struct SvtSelect SvtSelect;

#ifdef __cplusplus
extern "C" {
#endif
int PopupDialog_Close(PopupDialog *dialog);
PopupDialog *PopupDialog_Ctor(PopupDialog *self);
PopupDialog *PopupDialog_CtorEx(PopupDialog *self, int mode, int arg);
void PopupDialog_Draw(PopupDialog *popupDialog);
void PopupDialog_Dtor(PopupDialog *dialog, int flags);
int PopupDialog_IsOpen(PopupDialog *dialog);
void PopupDialog_PositionIcons(PopupDialog *panel);
void PopupDialog_SetHideDim(PopupDialog *dialog, unsigned char hideDim);
void PopupDialog_SetLayer(PopupDialog *dialog, int layer);
void PopupDialog_SetMode(PopupDialog *menu, int mode);
void PopupDialog_SetNoPause(PopupDialog *dialog, int noPause);
void PopupDialog_SetState(PopupDialog *dialog, int state);
void PopupDialog_SetText(PopupDialog *dialog, const char *item, int index);
void PopupDialog_Update(SvtSelect *svtSelect);
#ifdef __cplusplus
}
#endif

#endif
