#include "game/funcs.h"

extern "C" {
typedef unsigned int undefined4;
extern int g_AssetModels;
extern int g_AssetCollisions;
extern int g_AssetModelCount;
int FieldModel_Delete(...);

void AssetTable_Clear(void)
{
    int iVar1;
    int iVar2;
    iVar2 = 0;
    if (iVar2 < g_AssetModelCount) {
        iVar1 = 0;
        do {
            if ((*((void **)(g_AssetCollisions + iVar1))) != ((void *)0x0)) {
                File_Free((int)(*((void **)(g_AssetCollisions + iVar1))));
                *((undefined4 *)(g_AssetCollisions + iVar1)) = 0;
            }
            if ((*((int **)(g_AssetModels + iVar1))) != ((int *)0x0)) {
                FieldModel_Delete(*((int **)(g_AssetModels + iVar1)));
                *((undefined4 *)(g_AssetModels + iVar1)) = 0;
            }
            iVar2 = iVar2 + 1;
            iVar1 = iVar1 + 4;
        } while (iVar2 < g_AssetModelCount);
    }
    return;
}
}
