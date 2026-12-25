#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"
#include "game/field_model_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"

struct S1;

struct S1 {
    int models[1];
};

void AssetTable_SetModel(int model, int index)
{
    if ((index < g_AssetModelCount) == 0) {
        return;
    }
    ((S1 *)g_AssetModels)->models[index] = model;
}

int AssetTable_GetModel(int index)
{
    int ret;
    if ((index < g_AssetModelCount) == 0) {
        ret = 0x0;
    } else {
        ret = ((S1 *)g_AssetModels)->models[index];
    }
    return ret;
}

struct SetCollisionView;

struct SetCollisionView {
    int collisions[1];
};

void AssetTable_SetCollision(int collision, int index)
{
    if ((index < g_AssetCollisionCount) == 0) {
        return;
    }
    ((SetCollisionView *)g_AssetCollisions)->collisions[index] = collision;
}

struct GetCollisionView;

struct GetCollisionView {
    int collisions[1];
};

int AssetTable_GetCollision(int index)
{
    int ret;
    if ((index < g_AssetCollisionCount) == 0) {
        ret = 0x0;
    } else {
        ret = ((GetCollisionView *)g_AssetCollisions)->collisions[index];
    }
    return ret;
}

void AssetTable_Clear(void)
{
    int offset;
    int i;
    i = 0;
    if (i < g_AssetModelCount) {
        offset = 0;
        do {
            if ((*((void **)((*(int *)&g_AssetCollisions) + offset))) != (void *)0x0) {
                File_Free((void *)(int)(*((void **)((*(int *)&g_AssetCollisions) + offset))));
                *((unsigned int *)((*(int *)&g_AssetCollisions) + offset)) = 0;
            }
            if ((*((int **)((*(int *)&g_AssetModels) + offset))) != (int *)0x0) {
                FieldModel_Delete((FieldModel *)(*((int **)((*(int *)&g_AssetModels) + offset))));
                *((unsigned int *)((*(int *)&g_AssetModels) + offset)) = 0;
            }
            i = i + 1;
            offset = offset + 4;
        } while (i < g_AssetModelCount);
    }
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
