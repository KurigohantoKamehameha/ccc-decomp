#ifndef GAME_DUNGEON_MAP_FUNCS_H
#define GAME_DUNGEON_MAP_FUNCS_H

struct Vec3;

extern "C" {
int DungeonMap_IsBetween(void *o, Vec3 *p, Vec3 *a, Vec3 *b);
void *DungeonMap_Load(char *param_1);
void DungeonMap_Relocate(void *hArg);
}

#endif
