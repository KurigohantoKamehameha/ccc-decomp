#include "game/funcs.h"
struct AssetSelection;

extern "C" void SgEntry_Dtor(AssetSelection *assetSelection, int flag)
{
    if (assetSelection && (flag & 1))
        Mem_Free(assetSelection);
}
