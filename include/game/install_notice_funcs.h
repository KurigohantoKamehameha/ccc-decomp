#ifndef GAME_INSTALL_NOTICE_FUNCS_H
#define GAME_INSTALL_NOTICE_FUNCS_H

#include "game/addr.h"

typedef struct InstallNotice InstallNotice;

#ifdef __cplusplus
extern "C" {
#endif
void InstallNotice_Close(InstallNotice *installNotice);
void InstallNotice_Create(void);
void *InstallNotice_Ctor(void *oArg);
void InstallNotice_Draw(char *notice);
void InstallNotice_Dtor(InstallNotice *installNotice, int flag);
Addr InstallNotice_Get(void);
int InstallNotice_IsOpen(InstallNotice *installNotice);
void InstallNotice_Open(InstallNotice *installNotice, int skip);
void InstallNotice_Update(InstallNotice *installNotice);
#ifdef __cplusplus
}
#endif

#endif
