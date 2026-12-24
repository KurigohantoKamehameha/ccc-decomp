#include "game/mem_funcs.h"
#include "game/sg_entry_funcs.h"

void SgEntry_Dtor(AssetSelection *assetSelection, int flag)
{
    if (assetSelection && (flag & 1))
        Mem_Free(assetSelection);
}
