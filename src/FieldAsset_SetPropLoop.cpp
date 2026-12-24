#include "game/field_asset_funcs.h"

extern "C" int PropTable_SetModelLoop(int, int);

void FieldAsset_SetPropLoop(int a, int b)
{
    PropTable_SetModelLoop(a, b);
}
