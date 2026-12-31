#ifndef GAME_ITEM_MENU_GLOBALS_H
#define GAME_ITEM_MENU_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct ItemMenu ItemMenu;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(ItemMenu) g_ItemMenu;
extern AssetBuffer g_ItemMenuText;
extern char ItemMenu_vtable[];
#ifdef __cplusplus
}
#endif

#endif
