#include "game/asset_table_funcs.h"

struct S1;

struct S1 {
    int collisions[1];
};

extern "C" int g_AssetCollisionCount;
extern "C" S1 *g_AssetCollisions;

int AssetTable_GetCollision(int p0, int arg1, int arg2, int arg3)
{
    int ret;
    if ((p0 < g_AssetCollisionCount) == 0) {
        ret = 0x0;
    } else {
        ret = g_AssetCollisions->collisions[p0];
    }
    return ret;
}
