#include "game/bg_field_funcs.h"
#include "game/effect_funcs.h"
#include "game/field_effect_funcs.h"


void BgField_DeleteGroundEffect(BgField *bgField)
{
    int r0 = FieldEffect_FindById(0x22C300B);
    if (r0 == 0) {
        return;
    }
    Effect_RequestEnd((Effect *)r0);
    return;
}
