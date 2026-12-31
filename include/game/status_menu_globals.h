#ifndef GAME_STATUS_MENU_GLOBALS_H
#define GAME_STATUS_MENU_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct StatusMenu StatusMenu;

#ifdef __cplusplus
extern "C" {
#endif
extern int g_StatusDigitImages[];
extern REF(StatusMenu) g_StatusMenu;
extern REF(const char) g_StatusMenuPositionSurfacesSharCsr00Part;
extern AssetBuffer g_StatusMenuText;
extern int g_StatusPool;
extern char StatusMenu_vtable[];
#ifdef __cplusplus
}
#endif

#endif
