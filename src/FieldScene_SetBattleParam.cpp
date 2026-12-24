#include "game/field_scene.h"

extern "C" {
void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param)
{
    scene->battle = *param;
}
}
