#include "game/field_scene.h"

extern "C" FieldScene *Field_Get(void);

extern "C" void FieldTrap_SetStanOn(void)
{
    FieldScene *scene = Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        if (param)
            param->flags |= 0x80000;
    }
}
