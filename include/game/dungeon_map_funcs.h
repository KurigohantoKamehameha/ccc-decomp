#ifndef GAME_DUNGEON_MAP_FUNCS_H
#define GAME_DUNGEON_MAP_FUNCS_H

typedef struct Vec3 Vec3;

typedef struct DungeonMap DungeonMap;

#ifdef __cplusplus
extern "C" {
#endif
int DungeonMap_IsBetween(DungeonMap *o, Vec3 *position, Vec3 *from, Vec3 *to);
void *DungeonMap_Load(const char *path);
void DungeonMap_Relocate(void *mapArg);
#ifdef __cplusplus
}
#endif

#endif
