#include "game/asset_table_funcs.h"

struct S1;

struct S1 {
    int models[1];
};

extern "C" int g_AssetModelCount;
extern "C" S1 *g_AssetModels;

int AssetTable_GetModel(int p0, int arg1, int arg2, int arg3)
{
    int ret;
    if ((p0 < g_AssetModelCount) == 0) {
        ret = 0x0;
    } else {
        ret = g_AssetModels->models[p0];
    }
    return ret;
}
