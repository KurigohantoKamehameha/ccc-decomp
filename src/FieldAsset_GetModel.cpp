#include "game/field_asset_funcs.h"

extern "C" int AssetTable_GetModel(int);

int FieldAsset_GetModel(int a)
{
    return AssetTable_GetModel(a);
}
