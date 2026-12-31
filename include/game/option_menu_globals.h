#ifndef GAME_OPTION_MENU_GLOBALS_H
#define GAME_OPTION_MENU_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"

typedef struct OptionMenu OptionMenu;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(OptionMenu) g_OptionMenu;
extern REF(const char) g_OptionMenuOptCsr01Part;
extern REF(const char) g_OptionMenuOptCsr02Part;
extern AssetBuffer g_OptionMenuText;
extern char OptionMenu_vtable[];
#ifdef __cplusplus
}
#endif

#endif
