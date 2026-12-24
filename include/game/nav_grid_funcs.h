#ifndef GAME_NAV_GRID_FUNCS_H
#define GAME_NAV_GRID_FUNCS_H

struct NavGrid;
struct Vec3;

extern "C" {
void NavGrid_DirToVec(Vec3 *v, short d);
int NavGrid_FindNearbyCell(NavGrid *navGrid, Vec3 *pos, int r, Vec3 *out);
void NavGrid_Free(int a, int b, int c, int d);
void NavGrid_GetCellCenter(NavGrid *navGrid, Vec3 *in, Vec3 *out);
int NavGrid_GetDirection(NavGrid *navGrid, const void *a, const void *b);
short NavGrid_GetDistance(NavGrid *navGrid, const void *a, const void *b);
void *NavGrid_Load(char *name);
}

#endif
