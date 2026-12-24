#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"

struct S1;

struct S1 {
    int collisions[1];
};

void AssetTable_SetCollision(int p0, int p1)
{
    if ((p1 < g_AssetCollisionCount) == 0) {
        return;
    }
    ((S1 *)g_AssetCollisions)->collisions[p1] = p0;
    return;
}
