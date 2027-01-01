#include "game/ref.h"
#include "game/addr.h"
#include "game/asset_table_funcs.h"
#include "game/asset_table_globals.h"
#include "game/field_model_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

void AssetTable_Create(int count)
{
    unsigned int bytes;
    if (count > 0) {
        bytes = count * 4;
        g_AssetModels = (int *)Mem_NewArray(bytes);
        if (g_AssetModels) {
            memset(g_AssetModels, 0, bytes);
            g_AssetModelCount = count;
        }
        g_AssetCollisions = (int *)Mem_NewArray(bytes);
        if (g_AssetCollisions) {
            memset(g_AssetCollisions, 0, bytes);
            g_AssetCollisionCount = count;
        }
    }
}

void AssetTable_SetModel(Addr model, int index)
{
    if ((index < g_AssetModelCount) == 0) {
        return;
    }
    g_AssetModels[index] = model;
}

int AssetTable_GetModel(int index)
{
    int ret;
    if ((index < g_AssetModelCount) == 0) {
        ret = 0x0;
    } else {
        ret = g_AssetModels[index];
    }
    return ret;
}

void AssetTable_SetCollision(Addr collision, int index)
{
    if ((index < g_AssetCollisionCount) == 0) {
        return;
    }
    g_AssetCollisions[index] = collision;
}

int AssetTable_GetCollision(int index)
{
    int ret;
    if ((index < g_AssetCollisionCount) == 0) {
        ret = 0x0;
    } else {
        ret = g_AssetCollisions[index];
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
            if ((*((REF(void) *)AS_POINTER((*(int *)&g_AssetCollisions) + offset))) != (void *)0x0) {
                File_Free((void *)(Addr)(*((REF(void) *)AS_POINTER((*(int *)&g_AssetCollisions) + offset))));
                *((unsigned int *)AS_POINTER((*(int *)&g_AssetCollisions) + offset)) = 0;
            }
            if ((*((REF(int) *)AS_POINTER((*(int *)&g_AssetModels) + offset))) != (int *)0x0) {
                FieldModel_Delete((FieldModel *)(*((REF(int) *)AS_POINTER((*(int *)&g_AssetModels) + offset))));
                *((unsigned int *)AS_POINTER((*(int *)&g_AssetModels) + offset)) = 0;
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
