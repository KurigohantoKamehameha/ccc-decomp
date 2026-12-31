#ifndef GAME_INSTALL_NOTICE_GLOBALS_H
#define GAME_INSTALL_NOTICE_GLOBALS_H

#include "game/ref.h"

typedef struct InstallNotice InstallNotice;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(InstallNotice) g_InstallNotice;
extern char InstallNotice_vtable[];
#ifdef __cplusplus
}
#endif

#endif
