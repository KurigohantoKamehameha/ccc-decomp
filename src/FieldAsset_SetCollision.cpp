#include "game/field_asset_funcs.h"

extern "C" int AssetTable_SetCollision(int, int);

void FieldAsset_SetCollision(int a, int b)
{
    AssetTable_SetCollision(a, b);
}
