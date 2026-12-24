#include "game/field_asset_funcs.h"

extern "C" int AssetTable_GetCollision(int);

int FieldAsset_GetCollision(int a)
{
    return AssetTable_GetCollision(a);
}
