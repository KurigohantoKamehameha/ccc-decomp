#ifndef GAME_DIALOG_FUNCS_H
#define GAME_DIALOG_FUNCS_H

extern "C" {
void Dialog_Create(int a, int b, int c, int d);
void Dialog_Destroy(int a, int b, int c, int d);
int Dialog_GetError(void);
int Dialog_GetYesNoResult(void);
int Dialog_LoadAssets(void);
void Dialog_Open(int p0, int p1, int p2);
void Dialog_OpenItem(int p0, int p1, int p2);
void Dialog_OpenMode1(int p0, int p1);
void Dialog_OpenMode2(int p0, int p1, int p2);
void Dialog_OpenMode3(int a, int b, int c, int d);
void Dialog_OpenMode4(int a, int b, int c, int d);
void Dialog_OpenMode5(int p0, int p1);
void Dialog_OpenMode6(int p0, int p1);
int Dialog_StopScript(void);
void Dialog_Unload(void);
}

#endif
