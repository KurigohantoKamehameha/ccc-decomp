#include "game/asset_table_funcs.h"
#include "game/field_model_funcs.h"
#include "game/file_funcs.h"

extern "C" {
extern int g_AssetModels;
extern int g_AssetCollisions;
extern int g_AssetModelCount;

void AssetTable_Clear(int arg0, int arg1, int arg2, int arg3)
{
    int iVar1;
    int iVar2;
    iVar2 = 0;
    if (iVar2 < g_AssetModelCount) {
        iVar1 = 0;
        do {
            if ((*((void **)(g_AssetCollisions + iVar1))) != (void *)0x0) {
                File_Free((void *)(int)(*((void **)(g_AssetCollisions + iVar1))));
                *((unsigned int *)(g_AssetCollisions + iVar1)) = 0;
            }
            if ((*((int **)(g_AssetModels + iVar1))) != (int *)0x0) {
                FieldModel_Delete((FieldModel *)(*((int **)(g_AssetModels + iVar1))));
                *((unsigned int *)(g_AssetModels + iVar1)) = 0;
            }
            iVar2 = iVar2 + 1;
            iVar1 = iVar1 + 4;
        } while (iVar2 < g_AssetModelCount);
    }
    return;
}
}
