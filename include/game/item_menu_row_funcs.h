#ifndef GAME_ITEM_MENU_ROW_FUNCS_H
#define GAME_ITEM_MENU_ROW_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
Addr ItemMenuRow_Ctor(Addr row);
void ItemMenuRow_Dtor(Addr row, int mode);
#ifdef __cplusplus
}
#endif

#endif
