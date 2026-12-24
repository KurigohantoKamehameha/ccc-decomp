#include "game/field_asset_funcs.h"

extern "C" int AssetTable_Destroy();

void FieldAsset_Destroy(void)
{
    AssetTable_Destroy();
}
