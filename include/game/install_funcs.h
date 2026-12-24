#ifndef GAME_INSTALL_FUNCS_H
#define GAME_INSTALL_FUNCS_H

typedef struct Install Install;

#ifdef __cplusplus
extern "C" {
#endif
void Install_Dtor(Install *p0, int p1);
int Install_GetResult(Install *s);
void Install_GetStatus(Install *in);
int Install_IsInstalled(Install *p0);
int Install_OpenDiscDns(void);
int Install_OpenSavedDns(void);
int Install_QueryStatus(Install *install, int b, int c, int d);
void Install_SetDetail(int arg0, int arg1);
void Install_SetDirName(int arg0, int arg1);
int Install_SetMessage(int name, unsigned char off);
void Install_SetParentalLevel(Install *p0, int p1);
void Install_SetSaveTitle(int arg0, int arg1);
void Install_SetTitle(int arg0, int arg1);
void Install_SetTitleId(int arg0, int arg1);
int Install_Start(Install *p0);
void Install_Update(Install *in);
#ifdef __cplusplus
}
#endif

#endif
