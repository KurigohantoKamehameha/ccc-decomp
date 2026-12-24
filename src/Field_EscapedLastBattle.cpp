#include "game/field_scene.h"
#include "game/field_funcs.h"

int Field_EscapedLastBattle(void)
{
    FieldScene *scene = (FieldScene *)Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        return param->outcome == 2;
    }
    return 0;
}
