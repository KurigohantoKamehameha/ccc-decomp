#include "game/field_asset_funcs.h"

extern "C" int CollisionList_Clear();

void FieldAsset_ClearCollisions(void)
{
    CollisionList_Clear();
}
