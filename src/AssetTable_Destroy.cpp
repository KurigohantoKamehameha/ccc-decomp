#include "game/asset_table_funcs.h"
#include "game/mem_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_AssetModels;
extern int g_AssetCollisions;

void AssetTable_Destroy(void)
{
    AssetTable_Clear();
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
