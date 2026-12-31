#ifndef GAME_INSTALL_FUNCS_H
#define GAME_INSTALL_FUNCS_H

#include "game/addr.h"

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
void Install_SetDetail(Addr install, Addr detail);
void Install_SetDirName(Addr install, Addr dirName);
int Install_SetMessage(Addr name, unsigned char off);
void Install_SetParentalLevel(Install *install, int level);
void Install_SetSaveTitle(Addr install, Addr saveTitle);
void Install_SetTitle(Addr install, Addr title);
void Install_SetTitleId(Addr install, Addr titleId);
int Install_Start(Install *install);
void Install_Update(Install *install);
#ifdef __cplusplus
}
#endif

#endif
