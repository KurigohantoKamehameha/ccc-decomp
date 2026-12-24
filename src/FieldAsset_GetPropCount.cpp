#include "game/field_asset_funcs.h"

extern "C" int g_PropCount;

int FieldAsset_GetPropCount(void)
{
    return g_PropCount;
}
