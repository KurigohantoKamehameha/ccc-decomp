#include "game/asset_table_funcs.h"

struct S1;

struct S1 {
    int models[1];
};

extern "C" int g_AssetModelCount;
extern "C" S1 *g_AssetModels;

void AssetTable_SetModel(int p0, int p1, int arg2, int arg3)
{
    if ((p1 < g_AssetModelCount) == 0) {
        return;
    }
    g_AssetModels->models[p1] = p0;
    return;
}
