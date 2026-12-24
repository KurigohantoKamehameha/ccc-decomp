#include "game/field_asset_funcs.h"
#include "game/field_model_funcs.h"
#include "game/prop_table_funcs.h"

void FieldAsset_SetPropColor(int p0, int p1, int p2, int p3, int p4, int p5, float x0)
{
    int r0 = PropTable_Get(p0);
    if (r0 == 0) {
        return;
    }
    FieldModel_SetPaletteAnim((FieldModel *)r0, p1, p2, p3, p4, p5, x0);
    return;
}
