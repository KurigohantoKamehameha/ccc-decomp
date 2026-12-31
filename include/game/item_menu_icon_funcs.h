#ifndef GAME_ITEM_MENU_ICON_FUNCS_H
#define GAME_ITEM_MENU_ICON_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
Addr ItemMenuIcon_Ctor(Addr icon);
void ItemMenuIcon_Dtor(Addr icon, int mode);
#ifdef __cplusplus
}
#endif

#endif
