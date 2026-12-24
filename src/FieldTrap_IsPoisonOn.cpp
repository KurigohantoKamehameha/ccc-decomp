#include "game/field_scene.h"
#include "game/field_funcs.h"
#include "game/field_trap_funcs.h"

bool FieldTrap_IsPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & 0x40000) != 0;
    }
    return false;
}
