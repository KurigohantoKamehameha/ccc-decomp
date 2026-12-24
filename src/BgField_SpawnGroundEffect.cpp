#include "game/bg_field_funcs.h"
#include "game/field_effect_funcs.h"

extern "C" char D_22C300B[];

void BgField_SpawnGroundEffect(BgField *bgField)
{
    int r0 = FieldEffect_FindById((int)(&D_22C300B));
    if (r0 != 0) {
        return;
    }
    FieldEffect_Spawn((int)(&D_22C300B));
    return;
}
