#ifndef GAME_POPUP_DIALOG_FUNCS_H
#define GAME_POPUP_DIALOG_FUNCS_H

typedef struct PopupDialog PopupDialog;
typedef struct SvtSelect SvtSelect;

#ifdef __cplusplus
extern "C" {
#endif
int PopupDialog_Close(PopupDialog *dialog);
PopupDialog *PopupDialog_Ctor(PopupDialog *dialog);
PopupDialog *PopupDialog_CtorEx(PopupDialog *dialog, int mode, int noPause);
void PopupDialog_Draw(PopupDialog *popupDialog);
void PopupDialog_Dtor(PopupDialog *dialog, int flags);
int PopupDialog_IsOpen(PopupDialog *dialog);
void PopupDialog_PositionIcons(PopupDialog *dialog);
void PopupDialog_SetHideDim(PopupDialog *dialog, unsigned char hideDim);
void PopupDialog_SetLayer(PopupDialog *dialog, int layer);
void PopupDialog_SetMode(PopupDialog *dialog, int mode);
void PopupDialog_SetNoPause(PopupDialog *dialog, int noPause);
void PopupDialog_SetState(PopupDialog *dialog, int state);
void PopupDialog_SetText(PopupDialog *dialog, const char *text, int index);
void PopupDialog_Update(SvtSelect *svtSelect);
#ifdef __cplusplus
}
#endif

#endif
