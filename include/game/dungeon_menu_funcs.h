#ifndef GAME_DUNGEON_MENU_FUNCS_H
#define GAME_DUNGEON_MENU_FUNCS_H

#include "game/addr.h"

typedef struct DungeonMenu DungeonMenu;
typedef struct Mob Mob;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonMenu_CanApplyEffect(DungeonMenu *menu, int effectOp, int target);
int DungeonMenu_CanUseItem(DungeonMenu *dungeonMenu);
int DungeonMenu_CanUseSkill(DungeonMenu *dungeonMenu, int row);
void DungeonMenu_Close(DungeonMenu *menu);
DungeonMenu *DungeonMenu_Ctor(DungeonMenu *menu);
void DungeonMenu_Draw(DungeonMenu *dungeonMenu);
void DungeonMenu_DrawHelp(DungeonMenu *menu);
void DungeonMenu_DrawItemList(DungeonMenu *dungeonMenu);
void DungeonMenu_DrawSkillList(DungeonMenu *dungeonMenu);
void DungeonMenu_DrawTextAtPart(DungeonMenu *dungeonMenu, Mob *mob, float x, float y, int maxChars, int index, const char *text, int rgb, int align);
void DungeonMenu_Dtor(DungeonMenu *dungeonMenu, int flags);
int DungeonMenu_IsBlockedByFlag3E(int category, int id);
int DungeonMenu_IsBlockedByFlag42(int category, int id);
int DungeonMenu_IsItemBlocked(DungeonMenu *dungeonMenu, int category, int id);
int DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, Addr skillId);
void DungeonMenu_Open(void);
void DungeonMenu_ScrollList(DungeonMenu *menu, int index);
void DungeonMenu_SetArea(int area, int f194);
void DungeonMenu_SetupMob(DungeonMenu *dungeonMenu);
int DungeonMenu_Show(void);
void DungeonMenu_Unload(void);
void DungeonMenu_Update(DungeonMenu *menu);
void DungeonMenu_UpdateItemList(DungeonMenu *dungeonMenu);
void DungeonMenu_UpdateOpen(DungeonMenu *dungeonMenu);
void DungeonMenu_UpdateSkillList(DungeonMenu *dungeonMenu);
#ifdef __cplusplus
}
#endif

#endif
