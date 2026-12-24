#include "game/field_asset_funcs.h"

extern "C" int PropTable_Destroy();

void FieldAsset_DestroyProps(void)
{
    PropTable_Destroy();
}
