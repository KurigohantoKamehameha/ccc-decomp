#include "game/bg_field_funcs.h"
#include "game/field_effect_funcs.h"


void BgField_SpawnGroundEffect(BgField *bgField)
{
    int r0 = FieldEffect_FindById(0x22C300B);
    if (r0 != 0) {
        return;
    }
    FieldEffect_Spawn(0x22C300B);
    return;
}
