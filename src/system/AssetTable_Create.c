#include "game/asset_table_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/asset_table_globals.h"

void AssetTable_Create(int count)
{
    unsigned int bytes;
    if (count > 0) {
        bytes = count << 2;
        g_AssetModels = Mem_NewArray(bytes);
        if (g_AssetModels != ((unsigned int *)0x0)) {
            memset(g_AssetModels, 0, bytes);
            g_AssetModelCount = count;
        }
        g_AssetCollisions = Mem_NewArray(bytes);
        if (g_AssetCollisions != ((unsigned int *)0x0)) {
            memset(g_AssetCollisions, 0, bytes);
            g_AssetCollisionCount = count;
        }
    }
    return;
}
