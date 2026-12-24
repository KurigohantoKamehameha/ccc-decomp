#include "game/field_scene.h"
#include "game/field_funcs.h"
#include "game/field_trap_funcs.h"

void FieldTrap_ClearPoisonOn(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags &= ~0x40000;
    }
}
