#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"

struct S1;

struct S1 {
    int collisions[1];
};

int AssetTable_GetCollision(int p0)
{
    int ret;
    if ((p0 < g_AssetCollisionCount) == 0) {
        ret = 0x0;
    } else {
        ret = ((S1 *)g_AssetCollisions)->collisions[p0];
    }
    return ret;
}
