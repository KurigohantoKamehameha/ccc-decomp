#ifndef GAME_DUNGEON_ICON_FUNCS_H
#define GAME_DUNGEON_ICON_FUNCS_H

#include "game/bool.h"

#ifdef __cplusplus
extern "C" {
#endif
void DungeonIcon_BuildFieldPath(char *out, int size, int kind);
int DungeonIcon_FindIdByPath(const char *path);
#ifdef __cplusplus
int DungeonIcon_FindByChara(int id, bool isEx);
}
#endif

#endif
