#ifndef GAME_DUNGEON_LOG_FUNCS_H
#define GAME_DUNGEON_LOG_FUNCS_H

typedef struct DungeonHud DungeonHud;

#ifdef __cplusplus
extern "C" {
#endif
void DungeonLog_Clear(DungeonHud *dungeonHud);
void DungeonLog_Draw(DungeonHud *dungeonHud);
int DungeonLog_Pop(DungeonHud *dungeonHud);
void DungeonLog_Push(DungeonHud *hud, int speaker, const char *text, int voice, int time, int face, int unused, int unused2);
void DungeonLog_PushCharaMsg(DungeonHud *hud, int id, int unused);
void DungeonLog_SetCharaFace(DungeonHud *dungeonHud, int a1, int unused);
void DungeonLog_Update(DungeonHud *dungeonHud);
#ifdef __cplusplus
}
#endif

#endif
