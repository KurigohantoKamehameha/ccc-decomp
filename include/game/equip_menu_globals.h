#ifndef GAME_EQUIP_MENU_GLOBALS_H
#define GAME_EQUIP_MENU_GLOBALS_H

#include "game/ref.h"
#include "game/mob.h"

typedef struct EquipMenu EquipMenu;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(EquipMenu) g_EquipMenu;
extern REF(const char) g_EquipMenuCsl01Part;
extern REF(const char) g_EquipMenuEqpColonPart;
extern REF(const char) g_EquipMenuScrollbarPart;
extern REF(const char) g_EquipMenuSharCsr00Part;
extern LayoutColor g_StatDownColor;
extern LayoutColor g_StatUpColor;
extern char EquipMenu_vtable[];
#ifdef __cplusplus
}
#endif

#endif
