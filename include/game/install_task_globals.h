#ifndef GAME_INSTALL_TASK_GLOBALS_H
#define GAME_INSTALL_TASK_GLOBALS_H

#include "game/ref.h"

typedef struct InstallTask InstallTask;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(InstallTask) g_InstallTask;
extern char InstallTask_vtable[];
#ifdef __cplusplus
}
#endif

#endif
