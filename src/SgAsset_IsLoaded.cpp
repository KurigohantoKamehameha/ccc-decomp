#include "game/sg.h"

extern "C" int TexBank_Get(int, int);

extern "C" int SgAsset_IsLoaded(SgAsset *asset)
{
    if (!(asset->bank >= 0)) {
        return ((unsigned int)asset->kind < 1);
    }
    int result = TexBank_Get(asset->bank, asset->bank);
    return (result != 0);
}
