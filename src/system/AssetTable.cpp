#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"
#include "game/field_model_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"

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

int AssetTable_GetModel(int p0)
{
    int ret;
    if ((p0 < g_AssetModelCount) == 0) {
        ret = 0x0;
    } else {
        ret = ((S1 *)g_AssetModels)->models[p0];
    }
    return ret;
}

struct SetCollisionView;

struct SetCollisionView {
    int collisions[1];
};

void AssetTable_SetCollision(int p0, int p1)
{
    if ((p1 < g_AssetCollisionCount) == 0) {
        return;
    }
    ((SetCollisionView *)g_AssetCollisions)->collisions[p1] = p0;
    return;
}

struct GetCollisionView;

struct GetCollisionView {
    int collisions[1];
};

int AssetTable_GetCollision(int p0)
{
    int ret;
    if ((p0 < g_AssetCollisionCount) == 0) {
        ret = 0x0;
    } else {
        ret = ((GetCollisionView *)g_AssetCollisions)->collisions[p0];
    }
    return ret;
}

void AssetTable_Clear(void)
{
    int iVar1;
    int iVar2;
    iVar2 = 0;
    if (iVar2 < g_AssetModelCount) {
        iVar1 = 0;
        do {
            if ((*((void **)((*(int *)&g_AssetCollisions) + iVar1))) != (void *)0x0) {
                File_Free((void *)(int)(*((void **)((*(int *)&g_AssetCollisions) + iVar1))));
                *((unsigned int *)((*(int *)&g_AssetCollisions) + iVar1)) = 0;
            }
            if ((*((int **)((*(int *)&g_AssetModels) + iVar1))) != (int *)0x0) {
                FieldModel_Delete((FieldModel *)(*((int **)((*(int *)&g_AssetModels) + iVar1))));
                *((unsigned int *)((*(int *)&g_AssetModels) + iVar1)) = 0;
            }
            iVar2 = iVar2 + 1;
            iVar1 = iVar1 + 4;
        } while (iVar2 < g_AssetModelCount);
    }
    return;
}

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
