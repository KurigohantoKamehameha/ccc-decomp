#include "game/bg_field_funcs.h"
#include "game/effect_funcs.h"
#include "game/field_effect_funcs.h"

extern "C" char D_22C300B[];

void BgField_DeleteGroundEffect(BgField *bgField)
{
    int r0 = FieldEffect_FindById((int)(&D_22C300B));
    if (r0 == 0) {
        return;
    }
    Effect_RequestEnd((Effect *)r0);
    return;
}
