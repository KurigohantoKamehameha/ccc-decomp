#include "game/field_scene.h"

extern "C" FieldScene *Field_Get(void);

extern "C" bool FieldTrap_IsPoisonOn(void)
{
    FieldScene *scene = Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            return (param->flags & 0x40000) != 0;
    }
    return false;
}
