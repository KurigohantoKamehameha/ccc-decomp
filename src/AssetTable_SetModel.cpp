#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"

struct S1;

struct S1 {
    int models[1];
};

void AssetTable_SetModel(int p0, int p1)
{
    if ((p1 < g_AssetModelCount) == 0) {
        return;
    }
    ((S1 *)g_AssetModels)->models[p1] = p0;
    return;
}
