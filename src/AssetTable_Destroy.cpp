#ifdef __cplusplus
extern "C" {
#endif
int Mem_FreeHeap3(int);
int AssetTable_Clear();
extern int g_AssetModels;
extern int g_AssetCollisions;

void AssetTable_Destroy(int arg0, int arg1, int arg2, int arg3)
{
    AssetTable_Clear();
    if (g_AssetCollisions != 0) {
        Mem_FreeHeap3(g_AssetCollisions);
        g_AssetCollisions = 0;
    }
    if (g_AssetModels != 0) {
        Mem_FreeHeap3(g_AssetModels);
        g_AssetModels = 0;
    }
    g_AssetCollisions = 0;
    g_AssetModels = 0;
}

#ifdef __cplusplus
}
#endif
