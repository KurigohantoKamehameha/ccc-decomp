#include "game/field_asset_funcs.h"

extern "C" int AssetTable_Create(int);

void FieldAsset_Create(int a)
{
    AssetTable_Create(a);
}
