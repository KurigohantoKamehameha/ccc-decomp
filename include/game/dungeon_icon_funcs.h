#ifndef GAME_DUNGEON_ICON_FUNCS_H
#define GAME_DUNGEON_ICON_FUNCS_H

extern "C" {
void DungeonIcon_BuildFieldPath(char *out, int n, int kind);
int DungeonIcon_FindByChara(int id, bool alt);
int DungeonIcon_FindIdByPath(const char *path);
}

#endif
