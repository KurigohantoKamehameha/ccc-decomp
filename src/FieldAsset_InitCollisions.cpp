#include "game/field_asset_funcs.h"

extern "C" int CollisionList_Init();

void FieldAsset_InitCollisions(void)
{
    CollisionList_Init();
}
