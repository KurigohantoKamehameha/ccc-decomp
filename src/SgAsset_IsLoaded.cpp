#include "game/sg.h"
#include "game/sg_asset_funcs.h"
#include "game/tex_bank_funcs.h"

int SgAsset_IsLoaded(SgAsset *asset)
{
    if (!(asset->bank >= 0)) {
        return ((unsigned int)asset->kind < 1);
    }
    int result = (int)TexBank_Get(asset->bank);
    return (result != 0);
}
