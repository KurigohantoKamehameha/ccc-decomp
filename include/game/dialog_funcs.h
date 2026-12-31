#ifndef GAME_DIALOG_FUNCS_H
#define GAME_DIALOG_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void Dialog_Create(void);
void Dialog_Destroy(void);
Addr Dialog_GetError(void);
int Dialog_GetYesNoResult(void);
int Dialog_LoadAssets(void);
void Dialog_Open(int text, int noPause, int mode);
void Dialog_OpenItem(Addr text, int noPause, int mode);
void Dialog_OpenMode1(int text, int noPause);
void Dialog_OpenMode2(int text1, int text2, int noPause);
void Dialog_OpenMode3(int text);
void Dialog_OpenMode4(int text);
void Dialog_OpenMode5(int text1, int text2);
void Dialog_OpenMode6(int text1, int text2);
int Dialog_StopScript(void);
void Dialog_Unload(void);
#ifdef __cplusplus
}
#endif

#endif
