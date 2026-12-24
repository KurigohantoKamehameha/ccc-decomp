#include "game/battle_effect_loader_funcs.h"
#include "game/field_map_funcs.h"

struct S1 {
    char pad0[0x390];
    int fields;
};

void BattleEffectLoader_RequestField(void *p0Arg, int map, int arg2)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0->fields == 0) {
        return;
    }
    FieldMap_RequestPak((FieldMap *)p0->fields, map);
}
