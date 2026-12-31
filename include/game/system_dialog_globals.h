#ifndef GAME_SYSTEM_DIALOG_GLOBALS_H
#define GAME_SYSTEM_DIALOG_GLOBALS_H

#include "game/ref.h"

typedef struct SystemDialog SystemDialog;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(SystemDialog) g_SystemDialog;
extern char SystemDialog_vtable[];
#ifdef __cplusplus
}
#endif

#endif
