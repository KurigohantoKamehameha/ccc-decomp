#include "game/field_scene.h"
#include "game/field_scene_funcs.h"

extern "C" {
void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param)
{
    scene->battle = *param;
}
}
