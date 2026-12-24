#include "game/asset_table_funcs.h"

struct S1;

struct S1 {
    int collisions[1];
};

extern "C" int g_AssetCollisionCount;
extern "C" S1 *g_AssetCollisions;

void AssetTable_SetCollision(int p0, int p1, int arg2, int arg3)
{
    if ((p1 < g_AssetCollisionCount) == 0) {
        return;
    }
    g_AssetCollisions->collisions[p1] = p0;
    return;
}
