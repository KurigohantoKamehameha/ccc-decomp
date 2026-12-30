#ifndef GAME_DUNGEON_MAP_FUNCS_H
#define GAME_DUNGEON_MAP_FUNCS_H

typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonMap_IsBetween(void *o, Vec3 *p, Vec3 *a, Vec3 *b);
void *DungeonMap_Load(const char *path);
void DungeonMap_Relocate(void *hArg);
#ifdef __cplusplus
}
#endif

#endif
