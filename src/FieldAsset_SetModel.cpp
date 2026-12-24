#include "game/field_asset_funcs.h"

extern "C" int AssetTable_SetModel(int, int);

void FieldAsset_SetModel(int a, int b)
{
    AssetTable_SetModel(a, b);
}
