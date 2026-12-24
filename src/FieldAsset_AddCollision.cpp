#include "game/collision_list_funcs.h"
#include "game/field_asset_funcs.h"

int FieldAsset_AddCollision(int p0, int arg1, void *arg2)
{
    int r0 = CollisionList_Add(p0, 0, (int)arg2);
    return r0;
}
