#include "game/funcs.h"
typedef unsigned int undefined4;
typedef unsigned int uint;
extern int g_AssetModels;
extern int g_AssetCollisions;
extern int g_AssetModelCount;
extern int g_AssetCollisionCount;
int memset();

void AssetTable_Create(int param_1)
{
    uint p0;
    if (param_1 > 0) {
        p0 = param_1 << 2;
        g_AssetModels = Mem_NewArray(p0);
        if (g_AssetModels != ((undefined4 *)0x0)) {
            memset(g_AssetModels, 0, p0);
            g_AssetModelCount = param_1;
        }
        g_AssetCollisions = Mem_NewArray(p0);
        if (g_AssetCollisions != ((undefined4 *)0x0)) {
            memset(g_AssetCollisions, 0, p0);
            g_AssetCollisionCount = param_1;
        }
    }
    return;
}
