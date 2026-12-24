#include "game/asset_table_funcs.h"
#include "game/mem_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_AssetModels;
extern int g_AssetCollisions;

void AssetTable_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    AssetTable_Clear(arg0, arg1, arg2, arg3);
    if (g_AssetCollisions != 0) {
        Mem_FreeHeap3((void *)g_AssetCollisions);
        g_AssetCollisions = 0;
    }
    if (g_AssetModels != 0) {
        Mem_FreeHeap3((void *)g_AssetModels);
        g_AssetModels = 0;
    }
    g_AssetCollisions = 0;
    g_AssetModels = 0;
}

#ifdef __cplusplus
}
#endif
