#ifndef GAME_DUNGEON_LOG_FUNCS_H
#define GAME_DUNGEON_LOG_FUNCS_H

typedef struct DungeonHud DungeonHud;

#ifdef __cplusplus
extern "C" {
#endif
void DungeonLog_Clear(DungeonHud *dungeonHud);
void DungeonLog_Draw(DungeonHud *dungeonHud);
int DungeonLog_Pop(DungeonHud *dungeonHud);
void DungeonLog_Push(DungeonHud *dungeonHud, int p1, const char *p2, int z3, int a4, int p5, int arg6, int arg7);
void DungeonLog_PushCharaMsg(void *lArg, int id, int arg2);
void DungeonLog_SetCharaFace(DungeonHud *dungeonHud, int a1, int arg2);
void DungeonLog_Update(DungeonHud *dungeonHud);
#ifdef __cplusplus
}
#endif

#endif
