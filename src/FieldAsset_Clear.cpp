#include "game/field_asset_funcs.h"

extern "C" int AssetTable_Clear();

void FieldAsset_Clear(void)
{
    AssetTable_Clear();
}
