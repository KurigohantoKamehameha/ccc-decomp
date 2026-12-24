#include "game/field_asset_funcs.h"
#include "game/prop_table_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_PropCount;

int FieldAsset_GetProp(int arg0)
{
    if (arg0 < g_PropCount) {
        return PropTable_Get(arg0);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
