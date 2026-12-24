#ifndef GAME_DUNGEON_MENU_FUNCS_H
#define GAME_DUNGEON_MENU_FUNCS_H

typedef struct Card Card;
typedef struct DungeonMenu DungeonMenu;
typedef struct Mob Mob;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonMenu_CanApplyEffect(DungeonMenu *context, int mode, int target);
int DungeonMenu_CanUseItem(DungeonMenu *dungeonMenu);
int DungeonMenu_CanUseSkill(DungeonMenu *dungeonMenu, int id);
void DungeonMenu_Close(DungeonMenu *dungeonMenu);
int DungeonMenu_Ctor(DungeonMenu *dungeonMenu);
void DungeonMenu_Draw(DungeonMenu *dungeonMenu);
void DungeonMenu_DrawHelp(DungeonMenu *shop);
void DungeonMenu_DrawItemList(DungeonMenu *dungeonMenu);
void DungeonMenu_DrawSkillList(DungeonMenu *dungeonMenu);
void DungeonMenu_DrawTextAtPart(DungeonMenu *dungeonMenu, Mob *mob, int a, int index, float x, float y, const char *text, int rgb, int align);
void DungeonMenu_Dtor(DungeonMenu *dungeonMenu, int f);
int DungeonMenu_IsBlockedByFlag3E(int arg0, int arg1);
int DungeonMenu_IsBlockedByFlag42(int arg0, int arg1);
int DungeonMenu_IsItemBlocked(DungeonMenu *dungeonMenu, int a, int b);
int DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, int a);
void DungeonMenu_Open(void);
void DungeonMenu_ScrollList(DungeonMenu *screen, int index);
void DungeonMenu_SetArea(int p0, int p1);
void DungeonMenu_SetupMob(DungeonMenu *dungeonMenu);
int DungeonMenu_Show(void);
void DungeonMenu_Unload(void);
void DungeonMenu_Update(Card *card);
void DungeonMenu_UpdateItemList(DungeonMenu *dungeonMenu);
void DungeonMenu_UpdateOpen(DungeonMenu *dungeonMenu);
void DungeonMenu_UpdateSkillList(DungeonMenu *dungeonMenu);
#ifdef __cplusplus
}
#endif

#endif
