#ifndef GAME_NAV_GRID_FUNCS_H
#define GAME_NAV_GRID_FUNCS_H

#include "game/addr.h"

typedef struct NavGrid NavGrid;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void NavGrid_DirToVec(Vec3 *out, short dir);
int NavGrid_FindNearbyCell(NavGrid *navGrid, Vec3 *pos, int radius, Vec3 *out);
void NavGrid_Free(Addr navGrid);
void NavGrid_GetCellCenter(NavGrid *navGrid, Vec3 *in, Vec3 *out);
short NavGrid_GetDirection(NavGrid *navGrid, const void *from, const void *to);
short NavGrid_GetDistance(NavGrid *navGrid, const void *from, const void *to);
void *NavGrid_Load(char *name);
#ifdef __cplusplus
}
#endif

#endif
