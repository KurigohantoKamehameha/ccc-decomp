#ifndef GAME_DUNGEON_HUD_FUNCS_H
#define GAME_DUNGEON_HUD_FUNCS_H

#include "game/addr.h"

typedef struct DungeonHud DungeonHud;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
void DungeonHud_ClearAllMessages(void);
void DungeonHud_ClearLog(void);
void DungeonHud_ClearMessages(DungeonHud *dungeonHud);
void DungeonHud_Close(void);
void *DungeonHud_Ctor(void *hudArg);
void DungeonHud_Disable(void);
void DungeonHud_Draw(DungeonHud *dungeonHud);
void DungeonHud_DrawCounters(DungeonHud *hud);
void DungeonHud_DrawFloorNumber(DungeonHud *dungeonHud);
void DungeonHud_DrawMessage(DungeonHud *dungeonHud);
void DungeonHud_DrawMinimap(DungeonHud *dungeonHud);
void DungeonHud_DrawNumberAt(float range, Vec4 *pos, unsigned int damage, unsigned int kind, int side, unsigned int critical, void *level, int alpha);
void DungeonHud_DrawOverlay(DungeonHud *dungeonHud);
void DungeonHud_DrawSgIcons(DungeonHud *dungeonHud);
void DungeonHud_DrawWorldNumber(Addr unusedHud, Vec3WA *pos, int unused1, int unused2, int unused3, int unused4, Addr level, int alpha, float range);
void DungeonHud_Dtor(DungeonHud *dungeonHud, int flags);
void DungeonHud_Enable(void);
void DungeonHud_Hide(void);
void DungeonHud_HideCounters(void);
void DungeonHud_HideMap(void);
void DungeonHud_HideStatus(void);
int DungeonHud_IsTalking(void);
void DungeonHud_LoadMinimap(void);
void DungeonHud_Open(void);
void DungeonHud_PlayMotion2(void);
void DungeonHud_PlayMotion3(void);
int DungeonHud_PopMessage(DungeonHud *dungeonHud);
void DungeonHud_PushCharaMsg(int id);
void DungeonHud_PushLog(int speaker, const char *text, int voice, int time, int face);
void DungeonHud_SetEnemyFlag(int flagId, unsigned char isSet);
void DungeonHud_SetMinimapEnemyFlag(DungeonHud *dungeonHud, int flagId, unsigned char isSet);
void DungeonHud_SetupLayout(DungeonHud *s);
void DungeonHud_Show(void);
void DungeonHud_ShowCounters(void);
void DungeonHud_ShowMap(void);
void DungeonHud_ShowStatus(void);
void DungeonHud_Update(DungeonHud *dungeonHud);
void DungeonHud_UpdateGauges(DungeonHud *dungeonHud);
void DungeonHud_UpdateMessage(DungeonHud *dungeonHud);
#ifdef __cplusplus
}
#endif

#endif
