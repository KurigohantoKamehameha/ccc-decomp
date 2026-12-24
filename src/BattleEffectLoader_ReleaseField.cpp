#include "game/battle_effect_loader_funcs.h"
#include "game/field_map_funcs.h"

struct S1 {
    char pad0[0x390];
    int fields;
};

void BattleEffectLoader_ReleaseField(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0->fields == 0) {
        return;
    }
    FieldMap_ReleasePak((FieldMap *)p0->fields);
}
