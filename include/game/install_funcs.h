#ifndef GAME_INSTALL_FUNCS_H
#define GAME_INSTALL_FUNCS_H

typedef struct Install Install;

#ifdef __cplusplus
extern "C" {
#endif
void Install_Dtor(Install *install, int flag);
int Install_GetResult(Install *install);
void Install_GetStatus(Install *install);
int Install_IsInstalled(Install *install);
int Install_OpenDiscDns(void);
int Install_OpenSavedDns(void);
int Install_QueryStatus(Install *install, int status);
void Install_SetDetail(int install, int detail);
void Install_SetDirName(int install, int dirName);
int Install_SetMessage(int name, unsigned char off);
void Install_SetParentalLevel(Install *install, int level);
void Install_SetSaveTitle(int install, int saveTitle);
void Install_SetTitle(int install, int title);
void Install_SetTitleId(int install, int titleId);
int Install_Start(Install *install);
void Install_Update(Install *install);
#ifdef __cplusplus
}
#endif

#endif
