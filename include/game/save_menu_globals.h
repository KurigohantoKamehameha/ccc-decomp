#ifndef GAME_SAVE_MENU_GLOBALS_H
#define GAME_SAVE_MENU_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct SaveMenu SaveMenu;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(SaveMenu) g_SaveMenu;
extern AssetBuffer g_SaveMenuText;
extern char SaveMenu_vtable[];
#ifdef __cplusplus
}
#endif

#endif
