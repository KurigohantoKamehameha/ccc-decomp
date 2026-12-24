#include "game/field_asset_funcs.h"

extern "C" int PropTable_Create(int);

void FieldAsset_CreateProps(int a)
{
    PropTable_Create(a);
}
