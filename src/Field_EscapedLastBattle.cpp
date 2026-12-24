#include "game/field_scene.h"

extern "C" FieldScene *Field_Get(void);

extern "C" int Field_EscapedLastBattle(void) {
    FieldScene *scene = Field_Get();
    if (scene) {
        BattleParam *param = &scene->battle;
        return param->outcome == 2;
    }
    return 0;
}
